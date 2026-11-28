/* Octagonal_Shape class implementation: non-inline template functions.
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

#ifndef PPL_OCTAGONAL_SHAPE_TEMPLATES_HH
#define PPL_OCTAGONAL_SHAPE_TEMPLATES_HH 1

#include "Generator_System_defs.hh"
#include "Generator_System_inlines.hh"
#include "Congruence_System_defs.hh"
#include "Congruence_System_inlines.hh"
#include "Interval_defs.hh"
#include "Linear_Form_defs.hh"
#include "Shape_Congruence_Queries.hh"
#include "assertions.hh"
#include <vector>
#include <array>
#include <memory>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <type_traits>
#include <deque>
#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <ranges>
#include <numeric>

namespace Parma_Polyhedra_Library {

namespace Implementation {
namespace Octagonal_Shapes {

/*! \brief Assigns the upward average of two finite bounded integral bounds.

    The exact average lies between the operands. Ordering the larger operand
    first makes integer midpoint round upward without an overflowing sum.
    @satisfies PPL-SPEC-001146

  \param to
  The destination value, updated by the operation.
  \param a
  The first arithmetic operand.
  \param b
  The second finite operand of the average.
*/
template <typename Number>
inline void
finite_upward_average_assign(Number& to, const Number& a, const Number& b) {
  const auto& av = raw_value(a);
  const auto& bv = raw_value(b);
  raw_value(to) = (av < bv) ? std::midpoint(bv, av) : std::midpoint(av, bv);
}

/*! \brief Tests and assigns a representable half of a finite unary bound.

    Binary floating-point exactness is decided from the value, independently
    of FPU exception flags. Other coefficient types retain checked division.
    The destination is unchanged when a binary floating-point half is inexact.
    @satisfies PPL-SPEC-001234

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  \c true if an exactly representable half was assigned; \c false otherwise.
*/
template <typename Raw, typename Policy>
inline bool
exact_half_assign(Checked_Number<Raw, Policy>& to,
                  const Checked_Number<Raw, Policy>& from) {
  if constexpr (std::is_floating_point<Raw>::value
                && std::numeric_limits<Raw>::radix == 2) {
    const Raw value = from.raw_value();
    constexpr Raw twice_min = Raw(2) * std::numeric_limits<Raw>::min();
    if (std::fabs(value) < twice_min) {
      // std::numeric_limits<>::has_denorm is deprecated in C++23:
      // denorm_min() equals min() when the format has no subnormal values.
      if constexpr (std::numeric_limits<Raw>::denorm_min()
                    < std::numeric_limits<Raw>::min()) {
        constexpr Raw quantum = Raw(2) * std::numeric_limits<Raw>::denorm_min();
        if (std::fmod(value, quantum) != 0) {
          return false;
        }
      }
      else if (value != 0) {
        return false;
      }
      else {
        // Zero halves exactly even when the format has no subnormal values.
      }
    }
    div_2exp_assign_r(to, from, 1, ROUND_NOT_NEEDED);
    return true;
  }
  else {
    return div_2exp_assign_r(to, from, 1, ROUND_UP | ROUND_STRICT_RELATION)
      == V_EQ;
  }
}

} // namespace Octagonal_Shapes
} // namespace Implementation


/*!
  @satisfies PPL-SPEC-001163 */
template <typename T>
Octagonal_Shape<T>::Octagonal_Shape(const Polyhedron& ph,
                                    const Complexity_Class complexity)
  : matrix([&ph]() {
      (void) checked_space_dimension(ph.space_dimension(), "Octagonal_Shape(ph)");
      return dimension_type{0};
    }()),
    space_dim(0), status() {
  const dimension_type num_dimensions = ph.space_dimension();

  if (ph.marked_empty()) {
    Octagonal_Shape tmp(num_dimensions, EMPTY);
    m_swap(tmp);
    return;
  }

  if (num_dimensions == 0) {
    // The initial state already represents the zero-dimensional universe.
    return;
  }

  // Build from generators when we do not care about complexity
  // or when the process has polynomial complexity.
  if ((complexity == ANY_COMPLEXITY)
      || (!ph.has_pending_constraints() && ph.generators_are_up_to_date())) {
    Octagonal_Shape tmp(ph.generators());
    m_swap(tmp);
    return;
  }

  // We cannot afford exponential complexity, we do not have a complete set
  // of generators for the polyhedron, and the polyhedron is not trivially
  // empty or zero-dimensional.  Constraints, however, are up to date.
  PPL_ASSERT(ph.constraints_are_up_to_date());

  if (!ph.has_something_pending() && ph.constraints_are_minimized()) {
    // If the constraint system of the polyhedron is minimized,
    // the test `is_universe()' has polynomial complexity.
    if (ph.is_universe()) {
      *this = Octagonal_Shape(num_dimensions, UNIVERSE);
      return;
    }
  }

  // See if there is at least one inconsistent constraint in `ph.con_sys'.
  for (const Constraint& current_constraint : std::as_const(ph.con_sys)) {
    if (current_constraint.is_inconsistent()) {
      *this = Octagonal_Shape(num_dimensions, EMPTY);
      return;
    }
  }

  // If `complexity' allows it, use simplex to derive the exact (modulo
  // the fact that our OSs are topologically closed) variable bounds.
  if (complexity == SIMPLEX_COMPLEXITY) {
    MIP_Problem lp(num_dimensions);
    lp.set_optimization_mode(MAXIMIZATION);

    const Constraint_System& ph_cs = ph.constraints();
    if (!ph_cs.has_strict_inequalities()) {
      lp.add_constraints(ph_cs);
    }
    else {
      // Adding to `lp' a topologically closed version of `ph_cs'.
      for (const Constraint& c : std::as_const(ph_cs)) {
        if (c.is_strict_inequality()) {
          Linear_Expression expr(c.expression());
          lp.add_constraint(expr >= 0);
        }
        else {
          lp.add_constraint(c);
        }
      }
    }

    // Check for unsatisfiability.
    if (!lp.is_satisfiable()) {
      *this = Octagonal_Shape<T>(num_dimensions, EMPTY);
      return;
    }

    // Start with a universe OS that will be refined by the simplex.
    *this = Octagonal_Shape<T>(num_dimensions, UNIVERSE);
    // Get all the upper bounds.
    Generator g(point());
    PPL_DIRTY_TEMP_COEFFICIENT(numer);
    PPL_DIRTY_TEMP_COEFFICIENT(denom);
    for (dimension_type i = 0; i < num_dimensions; ++i) {
      Variable x(i);
      // Evaluate optimal upper bound for `x <= ub'.
      lp.set_objective_function(x);
      if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
        g = lp.optimizing_point();
        lp.evaluate_objective_function(g, numer, denom);
        numer *= 2;
        div_round_up(matrix[(2*i) + 1][2*i], numer, denom);
      }
      // Evaluate optimal upper bounds for `x + y <= ub'.
      for (dimension_type j = 0; j < i; ++j) {
        Variable y(j);
        lp.set_objective_function(x + y);
        if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
          g = lp.optimizing_point();
          lp.evaluate_objective_function(g, numer, denom);
          div_round_up(matrix[(2*i) + 1][2*j], numer, denom);
        }
      }
      // Evaluate optimal upper bound for `x - y <= ub'.
      for (dimension_type j = 0; j < num_dimensions; ++j) {
        if (i == j) {
          continue;
        }
        Variable y(j);
        lp.set_objective_function(x - y);
        if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
          g = lp.optimizing_point();
          lp.evaluate_objective_function(g, numer, denom);
          div_round_up(((i < j) ?
                        matrix[2*j][2*i]
                        : matrix[(2*i) + 1][(2*j) + 1]),
                       numer, denom);
        }
      }
      // Evaluate optimal upper bound for `y - x <= ub'.
      for (dimension_type j = 0; j < num_dimensions; ++j) {
        if (i == j) {
          continue;
        }
        Variable y(j);
        lp.set_objective_function(x - y);
        if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
          g = lp.optimizing_point();
          lp.evaluate_objective_function(g, numer, denom);
          div_round_up(((i < j)
                        ? matrix[2*j][2*i]
                        : matrix[(2*i) + 1][(2*j) + 1]),
                       numer, denom);
        }
      }
      // Evaluate optimal upper bound for `-x - y <= ub'.
      for (dimension_type j = 0; j < i; ++j) {
        Variable y(j);
        lp.set_objective_function(-x - y);
        if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
          g = lp.optimizing_point();
          lp.evaluate_objective_function(g, numer, denom);
          div_round_up(matrix[2*i][(2*j) + 1], numer, denom);
        }
      }
      // Evaluate optimal upper bound for `-x <= ub'.
      lp.set_objective_function(-x);
      if (lp.solve() == OPTIMIZED_MIP_PROBLEM) {
        g = lp.optimizing_point();
        lp.evaluate_objective_function(g, numer, denom);
        numer *= 2;
        div_round_up(matrix[2*i][(2*i) + 1], numer, denom);
      }
    }
    set_strongly_closed();
    PPL_ASSERT(OK());
    return;
  }

  // Extract easy-to-find bounds from constraints.
  PPL_ASSERT(complexity == POLYNOMIAL_COMPLEXITY);
  *this = Octagonal_Shape(num_dimensions, UNIVERSE);
  refine_with_constraints(ph.constraints());
}

/*!
  @satisfies PPL-SPEC-001162 */
template <typename T>
Octagonal_Shape<T>::Octagonal_Shape(const Generator_System& gs)
  : matrix(checked_space_dimension(gs.space_dimension(), "Octagonal_Shape(gs)")),
    space_dim(gs.space_dimension()),
    status() {
  const Generator_System::const_iterator gs_begin = gs.begin();
  const Generator_System::const_iterator gs_end = gs.end();
  if (gs_begin == gs_end) {
    // An empty generator system defines the empty polyhedron.
    set_empty();
    return;
  }

  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  typename OR_Matrix<N>::row_iterator mat_begin = matrix.row_begin();

  PPL_DIRTY_TEMP(N, tmp);
  // Amortize the sparse coefficient cache only for sufficiently large spaces.
  // First dimension using the sparse coefficient-pointer cache.
  constexpr dimension_type minimum_coefficient_cache_dimension = 64;
  const bool cache_coefficients
    = std::is_lvalue_reference_v<Coefficient_traits::const_reference>
      && space_dim >= minimum_coefficient_cache_dimension
      && gs.representation() == SPARSE;
  std::unique_ptr<const Coefficient*[]> coefficients;
  bool mat_initialized = false;
  bool point_seen = false;
  // Going through all the points and closure points.
  for (auto k = gs_begin; k != gs_end; ++k) {
    const Generator& g = *k;
    switch (g.type()) {
    case Generator::POINT:
      point_seen = true;
      FALLTHROUGH;
      // Fall through.
    case Generator::CLOSURE_POINT: {
      const auto expression = g.expression();
      if (cache_coefficients) {
        if (!coefficients) {
          coefficients.reset(new const Coefficient*[space_dim]);
        }
        // The immutable generator owns all borrowed coefficients.
        for (dimension_type i = 0; i < space_dim; ++i) {
          const Coefficient& c = expression.get(Variable(i));
          coefficients[i] = &c;
        }
      }
      const auto coefficient = [&](dimension_type i)
        -> Coefficient_traits::const_reference {
        return cache_coefficients ? *coefficients[i] : expression.get(Variable(i));
      };
      if (!mat_initialized) {
        // When handling the first (closure) point, we initialize the matrix.
        mat_initialized = true;
        const Coefficient& d = g.divisor();
        for (dimension_type i = 0; i < space_dim; ++i) {
          const Coefficient& g_i = coefficient(i);
          const dimension_type di = 2*i;
          row_reference x_i = *(mat_begin + di);
          row_reference x_ii = *(mat_begin + (di + 1));
          for (dimension_type j = 0; j < i; ++j) {
            const Coefficient& g_j = coefficient(j);
            const dimension_type dj = 2*j;
            // Set for any point the hyperplanes passing in the point
            // and having the octagonal gradient.
            // Let be P = [P_1, P_2, ..., P_n] point.
            // Hyperplanes: X_i - X_j = P_i - P_j.
            div_round_up(x_i[dj], g_j - g_i, d);
            div_round_up(x_ii[dj + 1], g_i - g_j, d);
            // Hyperplanes: X_i + X_j = P_i + P_j.
            div_round_up(x_i[dj + 1], -g_j - g_i, d);
            div_round_up(x_ii[dj], g_i + g_j, d);
          }
          // Hyperplanes: X_i = P_i.
          div_round_up(x_i[di + 1], -g_i - g_i, d);
          div_round_up(x_ii[di], g_i + g_i, d);
        }
      }
      else {
        // This is not the first point: the matrix already contains
        // valid values and we must compute maxima.
        const Coefficient& d = g.divisor();
        for (dimension_type i = 0; i < space_dim; ++i) {
          const Coefficient& g_i = coefficient(i);
          const dimension_type di = 2*i;
          row_reference x_i = *(mat_begin + di);
          row_reference x_ii = *(mat_begin + (di + 1));
          for (dimension_type j = 0; j < i; ++j) {
            const Coefficient& g_j = coefficient(j);
            const dimension_type dj = 2*j;
            // Set for any point the straight lines passing in the point
            // and having the octagonal gradient; compute maxima values.
            // Let be P = [P_1, P_2, ..., P_n] point.
            // Hyperplane: X_i - X_j = max (P_i - P_j, const).
            div_round_up(tmp, g_j - g_i, d);
            max_assign(x_i[dj], tmp);
            div_round_up(tmp, g_i - g_j, d);
            max_assign(x_ii[dj + 1], tmp);
            // Hyperplane: X_i + X_j = max (P_i + P_j, const).
            div_round_up(tmp, -g_j - g_i, d);
            max_assign(x_i[dj + 1], tmp);
            div_round_up(tmp, g_i + g_j, d);
            max_assign(x_ii[dj], tmp);
          }
          // Hyperplane: X_i = max (P_i, const).
          div_round_up(tmp, -g_i - g_i, d);
          max_assign(x_i[di + 1], tmp);
          div_round_up(tmp, g_i + g_i, d);
          max_assign(x_ii[di], tmp);
        }
      }
      break;
    }
    default:
      // Lines and rays temporarily ignored.
      break;
    }
  }

  if (!point_seen) {
    // The generator system is not empty, but contains no points.
    throw_invalid_argument("Octagonal_Shape(gs)",
                           "the non-empty generator system gs "
                           "contains no points.");
  }

  // Going through all the lines and rays.
  for (auto k = gs_begin; k != gs_end; ++k) {
    const Generator& g = *k;
    switch (g.type()) {
    case Generator::LINE:
        for (dimension_type i = 0; i < space_dim; ++i) {
          const Coefficient& g_i = g.coefficient(Variable(i));
          const dimension_type di = 2*i;
          row_reference x_i = *(mat_begin + di);
          row_reference x_ii = *(mat_begin + (di + 1));
          if (g_i == 0) {
            const auto expression = g.expression();
            for (dimension_type j = expression.first_nonzero(1, i + 1);
                 j <= i;
                 j = expression.first_nonzero(j + 1, i + 1)) {
              const dimension_type dj = 2*(j - 1);
#if defined(PPL_GMP_INTEGERS)
              assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
#else
              const Coefficient& g_j = expression.get(j);
              if (g_i != g_j) {
                assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i != -g_j) {
                assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
#endif
            }
          }
          else {
            for (dimension_type j = 0; j < i; ++j) {
              const Coefficient& g_j = g.coefficient(Variable(j));
              const dimension_type dj = 2*j;
              // Set for any line the right limit.
              if (g_i != g_j) {
                // Hyperplane: X_i - X_j <=/>= +Inf.
                assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i != -g_j) {
                // Hyperplane: X_i + X_j <=/>= +Inf.
                assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
            }
            // Hyperplane: X_i <=/>= +Inf.
            assign_r(x_i[di + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
            assign_r(x_ii[di], PLUS_INFINITY, ROUND_NOT_NEEDED);
          }
        }
      break;
    case Generator::RAY:
        for (dimension_type i = 0; i < space_dim; ++i) {
          const Coefficient& g_i = g.coefficient(Variable(i));
          const dimension_type di = 2*i;
          row_reference x_i = *(mat_begin + di);
          row_reference x_ii = *(mat_begin + (di + 1));
          if (g_i == 0) {
            const auto expression = g.expression();
            for (dimension_type j = expression.first_nonzero(1, i + 1);
                 j <= i;
                 j = expression.first_nonzero(j + 1, i + 1)) {
              const dimension_type dj = 2*(j - 1);
#if defined(PPL_GMP_INTEGERS)
              if (expression.get(j) > 0) {
                assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              else {
                assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
                assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
#else
              const Coefficient& g_j = expression.get(j);
              if (g_i < g_j) {
                assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i > g_j) {
                assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i < -g_j) {
                assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i > -g_j) {
                assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
#endif
            }
          }
          else {
            for (dimension_type j = 0; j < i; ++j) {
              const Coefficient& g_j = g.coefficient(Variable(j));
              const dimension_type dj = 2*j;
              // Set for any ray the right limit in the case
              // of the binary constraints.
              if (g_i < g_j) {
                // Hyperplane: X_i - X_j >= +Inf.
                assign_r(x_i[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i > g_j) {
                // Hyperplane: X_i - X_j <= +Inf.
                assign_r(x_ii[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i < -g_j) {
                // Hyperplane: X_i + X_j >= +Inf.
                assign_r(x_i[dj + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              if (g_i > -g_j) {
                // Hyperplane: X_i + X_j <= +Inf.
                assign_r(x_ii[dj], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
            }
            // Case: unary constraints.
            if (g_i < 0) {
              // Hyperplane: X_i  = +Inf.
              assign_r(x_i[di + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
            if (g_i > 0) {
              // Hyperplane: X_i  = +Inf.
              assign_r(x_ii[di], PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
          }
        }
      break;
    default:
      // Points and closure points already dealt with.
      break;
    }
  }
  set_strongly_closed();
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::add_extracted_octagonal_constraint(
    dimension_type i, dimension_type j, dimension_type num_vars,
    Coefficient_traits::const_reference coefficient, const Constraint& c) {
  // Use the original constant and signed coefficient. Doubling a unary
  // constant or taking the absolute coefficient can exceed Coefficient,
  // even when the resulting bound fits the matrix's storage type.
  PPL_DIRTY_TEMP(mpq_class, exact);
  div_round_up(exact, c.inhomogeneous_term(), coefficient);
  if (coefficient < 0) {
    exact = -exact;
  }
  if (num_vars == 1) {
    exact *= 2;
  }

  PPL_DIRTY_TEMP(N, bound);
  assign_r(bound, exact, ROUND_UP);
  add_octagonal_constraint(i, j, bound);

  if (c.is_equality()) {
    exact = -exact;
    assign_r(bound, exact, ROUND_UP);
    using Implementation::Octagonal_Shapes::coherent_index;
    add_octagonal_constraint(coherent_index(i), coherent_index(j), bound);
  }
}

/*! Normalizes supported primitive constraints used by system construction.
    @satisfies PPL-SPEC-001151
    @satisfies PPL-SPEC-001167
*/
template <typename T>
void
Octagonal_Shape<T>::add_constraint(const Constraint& c) {
  const dimension_type c_space_dim = c.space_dimension();
  // Dimension-compatibility check.
  if (c_space_dim > space_dim) {
    throw_dimension_incompatible("add_constraint(c)", c);
  }
  // Get rid of strict inequalities.
  if (c.is_strict_inequality()) {
    if (c.is_inconsistent()) {
      set_empty();
      return;
    }
    if (c.is_tautological()) {
      return;
    }
    // Nontrivial strict inequalities are not allowed.
    throw_invalid_argument("add_constraint(c)",
                           "strict inequalities are not allowed");
  }

  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  // Constraints that are not octagonal differences are not allowed.
  if (!Octagonal_Shape_Helper
    ::extract_octagonal_difference(c, c_space_dim, num_vars,
                                   i, j, coeff)) {
    throw_invalid_argument("add_constraint(c)",
                           "c is not an octagonal constraint");
  }

  if (num_vars == 0) {
    // Dealing with a trivial constraint (not a strict inequality).
    if ((c.inhomogeneous_term() < 0)
        || (c.is_equality() && (c.inhomogeneous_term() != 0))) {
      set_empty();
    }
    return;
  }

  add_extracted_octagonal_constraint(i, j, num_vars, coeff, c);
  PPL_ASSERT(OK());
}

/*! Applies supported equality and constant-congruence construction rules.
    @satisfies PPL-SPEC-001152
    @satisfies PPL-SPEC-001168
*/
template <typename T>
void
Octagonal_Shape<T>::add_congruence(const Congruence& cg) {
  const dimension_type cg_space_dim = cg.space_dimension();
  // Dimension-compatibility check:
  // the dimension of `cg' can not be greater than space_dim.
  if (space_dimension() < cg_space_dim) {
    throw_dimension_incompatible("add_congruence(cg)", cg);
  }

  // Handle the case of proper congruences first.
  if (cg.is_proper_congruence()) {
    if (cg.is_tautological()) {
      return;
    }
    if (cg.is_inconsistent()) {
      set_empty();
      return;
    }
    // Non-trivial and proper congruences are not allowed.
    throw_invalid_argument("add_congruence(cg)",
                           "cg is a non-trivial, proper congruence");
  }

  PPL_ASSERT(cg.is_equality());
  Constraint c(cg);
  add_constraint(c);
}
/*!
  @satisfies PPL-SPEC-001237 */
template <typename T>
template <typename Interval_Info>
void
Octagonal_Shape<T>::refine_with_linear_form_inequality(
                    const Linear_Form< Interval<T, Interval_Info> >& left,
                    const Linear_Form< Interval<T, Interval_Info> >& right) {

  // Check that T is a floating point type.
  static_assert(!std::numeric_limits<T>::is_exact,
                "Octagonal_Shape<T>::refine_with_linear_form_inequality:"
                " T not a floating point type.");

  // Dimension-compatibility checks.
  // The dimensions of `left' and `right' should not be greater than the
  // dimension of `*this'.
  const dimension_type left_space_dim = left.space_dimension();
  if (space_dim < left_space_dim) {
    throw_dimension_incompatible(
          "refine_with_linear_form_inequality(left, right)", "left", left);
  }

  const dimension_type right_space_dim = right.space_dimension();
  if (space_dim < right_space_dim) {
    throw_dimension_incompatible(
          "refine_with_linear_form_inequality(left, right)", "right", right);
  }
  if (marked_empty()) {
    return;
  }
  typedef Interval<T, Interval_Info> FP_Interval_Type;
  if constexpr (Interval_Info::may_be_empty) {
    if (left.inhomogeneous_term().is_empty()
        || right.inhomogeneous_term().is_empty()) {
      return;
    }
  }
  // Number of non-zero coefficients in `left': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type left_t = 0;
  // Highest variable index with a non-zero coefficient in `left', if any.
  dimension_type left_w_id = 0;
  // Number of non-zero coefficients in `right': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type right_t = 0;
  // Highest variable index with a non-zero coefficient in `right', if any.
  dimension_type right_w_id = 0;

  // Count at most two nonzero terms, retaining the highest variable index.
  // Even after finding two terms, policies that admit empty factors require
  // checking every remaining coefficient before taking the general path.
  /*
    Classifies a form's support while rejecting empty coefficient intervals.

    Counts at most two nonzero terms, retaining the highest variable index.
    Policies admitting empty factors require scanning the remaining terms
    even after the general-case classification is known.
  */
  const auto scan = [](const Linear_Form<FP_Interval_Type>& form,
                       dimension_type dimension, dimension_type& terms,
                       dimension_type& variable) {
    for (dimension_type i = dimension; i-- > 0; ) {
      const FP_Interval_Type& coefficient = form.coefficient(Variable(i));
      if (coefficient != 0) {
        if constexpr (Interval_Info::may_be_empty) {
          if (coefficient.is_empty()) {
            return false;
          }
        }
        if (terms++ == 1) {
          if constexpr (Interval_Info::may_be_empty) {
            while (i != 0) {
              if (form.coefficient(Variable(--i)).is_empty()) {
                return false;
              }
            }
          }
          break;
        }
        variable = i;
      }
    }
    return true;
  };
  if (!scan(left, left_space_dim, left_t, left_w_id)
      || !scan(right, right_space_dim, right_t, right_w_id)) {
    return;
  }

  if ((left_t == 0) && (right_t == 0)) {
    // Constant-only constraints remain the analyzer's responsibility.
    PPL_ASSERT(OK());
    return;
  }
  if ((left_t <= 1) && (right_t <= 1)) {
    const auto sign = [](const FP_Interval_Type& coefficient) {
      return (coefficient == 1) ? 1 : (coefficient == -1) ? -1 : 0;
    };
    const int left_sign = (left_t == 1)
      ? sign(left.coefficient(Variable(left_w_id))) : 0;
    const int right_sign = (right_t == 1)
      ? sign(right.coefficient(Variable(right_w_id))) : 0;
    if (((left_t == 0) || (left_sign != 0))
        && ((right_t == 0) || (right_sign != 0))) {
      dimension_type i;
      dimension_type j;
      const bool double_bound = (left_t == 0) || (right_t == 0);
      if (left_t == 0) {
        i = (2*right_w_id) + (right_sign < 0);
        j = i ^ 1;
      }
      else if (right_t == 0) {
        j = (2*left_w_id) + (left_sign < 0);
        i = j ^ 1;
      }
      else {
        // The matrix encodes signed(j) - signed(i) <= bound.
        i = (2*right_w_id) + (right_sign < 0);
        j = (2*left_w_id) + (left_sign < 0);
        if (i == j) {
          // Equal signed variables cancel, leaving a constant-only guard.
          PPL_ASSERT(OK());
          return;
        }
        if (left_w_id > right_w_id) {
          // Use the coherent pair stored in the other matrix half.
          std::swap(i, j);
          i ^= 1;
          j ^= 1;
        }
      }
      PPL_DIRTY_TEMP(N, bound);
      sub_assign_r(bound, right.inhomogeneous_term().upper(),
                   left.inhomogeneous_term().lower(), ROUND_UP);
      // A single variable has a doubled unary matrix encoding. Opposite
      // signs on the same variable already supply that factor of two.
      if (double_bound) {
        mul_2exp_assign_r(bound, bound, 1, ROUND_UP);
      }
      add_octagonal_constraint(i, j, bound);
      PPL_ASSERT(OK());
      return;
    }
  }

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;

  // General case.

  // FIRST, update the binary constraints for each pair of DIFFERENT variables
  // in `left' and `right'.

  // Declare temporaries outside of the loop.
  PPL_DIRTY_TEMP(N, low_coeff);
  PPL_DIRTY_TEMP(N, high_coeff);
  PPL_DIRTY_TEMP(N, upper_bound);

  Linear_Form<FP_Interval_Type> right_minus_left(right);
  right_minus_left -= left;

  dimension_type max_w_id = std::max(left_w_id, right_w_id);
  for (dimension_type first_v = 0; first_v < max_w_id; ++first_v) {
    for (dimension_type second_v = first_v + 1;
         second_v <= max_w_id; ++second_v) {
      const FP_Interval_Type& lfv_coefficient =
                        left.coefficient(Variable(first_v));
      const FP_Interval_Type& lsv_coefficient =
                        left.coefficient(Variable(second_v));
      const FP_Interval_Type& rfv_coefficient =
                        right.coefficient(Variable(first_v));
      const FP_Interval_Type& rsv_coefficient =
                        right.coefficient(Variable(second_v));
      // We update the constraints only when both variables appear in at
      // least one argument.
      bool do_update = false;
      assign_r(low_coeff, lfv_coefficient.lower(), ROUND_NOT_NEEDED);
      assign_r(high_coeff, lfv_coefficient.upper(), ROUND_NOT_NEEDED);
      if ((low_coeff != 0) || (high_coeff != 0)) {
        assign_r(low_coeff, lsv_coefficient.lower(), ROUND_NOT_NEEDED);
        assign_r(high_coeff, lsv_coefficient.upper(), ROUND_NOT_NEEDED);
        if ((low_coeff != 0) || (high_coeff != 0)) {
          do_update = true;
        }
        else {
          assign_r(low_coeff, rsv_coefficient.lower(), ROUND_NOT_NEEDED);
          assign_r(high_coeff, rsv_coefficient.upper(), ROUND_NOT_NEEDED);
          if ((low_coeff != 0) || (high_coeff != 0)) {
            do_update = true;
          }
        }
      }
      else {
        assign_r(low_coeff, rfv_coefficient.lower(), ROUND_NOT_NEEDED);
        assign_r(high_coeff, rfv_coefficient.upper(), ROUND_NOT_NEEDED);
        if ((low_coeff != 0) || (high_coeff != 0)) {
          assign_r(low_coeff, lsv_coefficient.lower(), ROUND_NOT_NEEDED);
          assign_r(high_coeff, lsv_coefficient.upper(), ROUND_NOT_NEEDED);
          if ((low_coeff != 0) || (high_coeff != 0)) {
            do_update = true;
          }
          else {
            assign_r(low_coeff, rsv_coefficient.lower(), ROUND_NOT_NEEDED);
            assign_r(high_coeff, rsv_coefficient.upper(), ROUND_NOT_NEEDED);
            if ((low_coeff != 0) || (high_coeff != 0)) {
              do_update = true;
            }
          }
        }
      }

      if (do_update) {
        Variable first(first_v);
        Variable second(second_v);
        dimension_type n_first_var = first_v * 2;
        dimension_type n_second_var = second_v * 2;
        linear_form_upper_bound(right_minus_left - first + second,
                                upper_bound);
        add_octagonal_constraint(n_second_var + 1, n_first_var + 1,
                                 upper_bound);
        linear_form_upper_bound(right_minus_left + first + second,
                                upper_bound);
        add_octagonal_constraint(n_second_var + 1, n_first_var, upper_bound);
        linear_form_upper_bound(right_minus_left - first - second,
                                upper_bound);
        add_octagonal_constraint(n_second_var, n_first_var + 1, upper_bound);
        linear_form_upper_bound(right_minus_left + first - second,
                                upper_bound);
        add_octagonal_constraint(n_second_var, n_first_var, upper_bound);
      }
    }
  }

  // Finally, update the unary constraints.
  for (dimension_type v = 0; v <= max_w_id; ++v) {
    const FP_Interval_Type& lv_coefficient =
                        left.coefficient(Variable(v));
    const FP_Interval_Type& rv_coefficient =
                        right.coefficient(Variable(v));
    // We update the constraints only if v appears in at least one of the
    // two arguments.
    bool do_update = false;
    assign_r(low_coeff, lv_coefficient.lower(), ROUND_NOT_NEEDED);
    assign_r(high_coeff, lv_coefficient.upper(), ROUND_NOT_NEEDED);
    if ((low_coeff != 0) || (high_coeff != 0)) {
      do_update = true;
    }
    else {
      assign_r(low_coeff, rv_coefficient.lower(), ROUND_NOT_NEEDED);
      assign_r(high_coeff, rv_coefficient.upper(), ROUND_NOT_NEEDED);
      if ((low_coeff != 0) || (high_coeff != 0)) {
        do_update = true;
      }
    }

    if (do_update) {
      Variable var(v);
      dimension_type n_var = 2 * v;
      /*
        VERY DIRTY trick: since we need to keep the old unary constraints
        while computing the new ones, we momentarily keep the new coefficients
        in the main diagonal of the matrix. They will be moved later.
      */
      linear_form_upper_bound(right_minus_left + var, upper_bound);
      mul_2exp_assign_r(matrix[n_var + 1][n_var + 1], upper_bound, 1,
                        ROUND_UP);
      linear_form_upper_bound(right_minus_left - var, upper_bound);
      mul_2exp_assign_r(matrix[n_var][n_var], upper_bound, 1,
                        ROUND_UP);
    }
  }

  /*
    Now move the newly computed coefficients from the main diagonal to
    their proper place, and restore +infinity on the diagonal.
  */
  row_iterator m_ite = matrix.row_begin();
  row_iterator m_end = matrix.row_end();
  for (dimension_type i = 0; m_ite != m_end; i += 2) {
    row_reference upper = *m_ite;
    N& ul = upper[i];
    add_octagonal_constraint(i, i + 1, ul);
    assign_r(ul, PLUS_INFINITY, ROUND_NOT_NEEDED);
    ++m_ite;
    row_reference lower = *m_ite;
    N& lr = lower[i + 1];
    add_octagonal_constraint(i + 1, i, lr);
    assign_r(lr, PLUS_INFINITY, ROUND_NOT_NEEDED);
    ++m_ite;
  }
  PPL_ASSERT(OK());
}

/*! Refines an affine guard without discarding its nonrepresentable parts.
    @satisfies PPL-SPEC-001210
    @satisfies PPL-SPEC-001211 */
template <typename T>
void
Octagonal_Shape<T>::refine_affine_guard(const Constraint& c) {
  PPL_ASSERT(!c.is_strict_inequality());
  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  if (Octagonal_Shape_Helper::extract_octagonal_difference(
        c, c.space_dimension(), num_vars, i, j, coeff)) {
    refine_no_check(c);
    return;
  }

  const Linear_Expression expression(c.expression());
  const auto isolate = [&](const Linear_Expression& direction) {
    strong_closure_assign();
    if (marked_empty()) {
      return;
    }
    // expression >= 0 implies direction >= direction - expression.
    // Optimizing the residual preserves correlations among its variables.
    // Keep rational bounds until native matrix insertion: integral octagon
    // cells can retain half units that a scalar integer interval would lose.
    const Linear_Expression rest = direction - expression;
    PPL_DIRTY_TEMP_COEFFICIENT(bound_n);
    PPL_DIRTY_TEMP_COEFFICIENT(bound_d);
    bool included = false;
    if (minimize(rest, bound_n, bound_d, included)) {
      refine_no_check(bound_d * direction >= bound_n);
    }
    if (c.is_equality() && maximize(rest, bound_n, bound_d, included)) {
      refine_no_check(bound_d * direction <= bound_n);
    }
  };
  // One finite pass over native directions formed from one coefficient or
  // a matching pair. It need not reach a fixed point or a least abstraction.
  for (auto k = expression.begin(), end = expression.end(); k != end; ++k) {
    const Coefficient& a = *k;
    const Linear_Expression unary = a*k.variable();
    isolate(unary);
    if (marked_empty()) {
      return;
    }
    auto next = k;
    for (++next; next != end; ++next) {
      if ((a == *next) || (a == -*next)) {
        isolate(unary + *next * next.variable());
        if (marked_empty()) {
          return;
        }
      }
    }
  }
}

template <typename T>
void
Octagonal_Shape<T>::refine_no_check(const Constraint& c) {
  PPL_ASSERT(!marked_empty());
  const dimension_type c_space_dim = c.space_dimension();
  PPL_ASSERT(c_space_dim <= space_dim);

  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  // Constraints that are not octagonal differences are ignored.
  if (!Octagonal_Shape_Helper
    ::extract_octagonal_difference(c, c_space_dim, num_vars,
                                   i, j, coeff)) {
    return;
  }

  if (num_vars == 0) {
    const Coefficient& c_inhomo = c.inhomogeneous_term();
    // Dealing with a trivial constraint (maybe a strict inequality).
    if ((c_inhomo < 0)
        || ((c_inhomo != 0) && c.is_equality())
        || ((c_inhomo == 0) && c.is_strict_inequality())) {
      set_empty();
    }
    return;
  }

  add_extracted_octagonal_constraint(i, j, num_vars, coeff, c);
  PPL_ASSERT(OK());
}

/*! Certifies when unary restrictions completely determine the represented set.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
bool
Octagonal_Shape<T>::native_box_certificate() const {
  PPL_ASSERT(!marked_empty());
  // Exact inverse unaries fix a unique rational point. The caller has
  // certified nonemptiness, so every remaining bound holds at that point.
  const dimension_type size = matrix.num_rows();
  bool point = true;
  for (dimension_type i = 0; i < size; i += 2) {
    const N& first = matrix_at(i, i ^ 1);
    const N& second = matrix_at(i ^ 1, i);
    if (is_plus_infinity(first) || is_plus_infinity(second)
        || !is_additive_inverse(first, second)) {
      point = false;
      break;
    }
  }
  if (point) {
    return true;
  }
  // Unary constraints alone suffice if their outward half-sums imply
  // every finite stored binary constraint. Missing binary bounds impose
  // no condition, so their targets need not be exactly representable.
  PPL_DIRTY_TEMP(N, half_sum);
  for (dimension_type i = 0; i < size; ++i) {
    const N& upper = matrix_at(i, i ^ 1);
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      const N& bound = matrix_at(i, j);
      if ((i == j) || (j == (i ^ 1)) || is_plus_infinity(bound)) {
        continue;
      }
      const N& lower = matrix_at(j ^ 1, j);
      if (is_plus_infinity(upper) || is_plus_infinity(lower)) {
        return false;
      }
      add_assign_r(half_sum, upper, lower, ROUND_UP);
      div_2exp_assign_r(half_sum, half_sum, 1, ROUND_UP);
      if (is_plus_infinity(half_sum) || is_minus_infinity(half_sum)
          || (half_sum > bound)) {
        return false;
      }
    }
  }
  return true;
}

/*! Certifies an interior candidate against exact signed-coordinate constraints.
    @satisfies PPL-SPEC-001153
*/
template <typename T>
bool
Octagonal_Shape<T>::native_quarter_grid_certificate(
  const std::vector<N>& point) const {
#if PPL_SUPPORTED_DOUBLE
  // -E> deliberate B.NOMAGICC :INTERIOR_FLOAT_WIDTH The condition checks binary value-bit precision.
  if constexpr (std::is_floating_point<coefficient_type_base>::value
                && std::numeric_limits<coefficient_type_base>::is_iec559
                && std::numeric_limits<coefficient_type_base>::radix == 2
                && std::numeric_limits<coefficient_type_base>::digits > 64) { // -E> L:INTERIOR_FLOAT_WIDTH
    if constexpr (std::is_same<typename Float<coefficient_type_base>::Binary,
                               float_ieee754_quad>::value
                  && std::is_same<typename Float<double>::Binary,
                                  float_ieee754_double>::value
                  && std::numeric_limits<double>::is_iec559
                  && std::numeric_limits<double>::radix == 2
                  && std::numeric_limits<double>::digits
                       == (static_cast<int>(float_ieee754_double::MANTISSA_BITS) + 1)
                  && sizeof(coefficient_type_base)
                       == sizeof(float_ieee754_quad)
                  && sizeof(double) == sizeof(float_ieee754_double)) {
      const dimension_type size = matrix.num_rows();
      std::vector<double> approximate(size);
      // Fourfold coordinates are bounded by 2^52; differences fit 53 bits.
      // Maximum coordinate magnitude before quarter-grid scaling.
      constexpr double maximum_quarter_grid_coordinate = 0x1p50;
      // Multiplier mapping quarter-grid coordinates to integers.
      constexpr int quarter_grid_scale = 4;
      // Reciprocal of the quarter-grid multiplier.
      constexpr double inverse_quarter_grid_scale = 1.0 / quarter_grid_scale;
      // Value bits in one source binary64 storage word.
      constexpr unsigned int single_word_bits
        = std::numeric_limits<std::uint32_t>::digits;
      // Value bits in one target binary128 storage word.
      constexpr unsigned int double_word_bits
        = std::numeric_limits<std::uint64_t>::digits;
      // Stored fraction bits in the source high word.
      constexpr unsigned int source_high_fraction_bits
        = float_ieee754_double::MANTISSA_BITS - single_word_bits;
      // Stored fraction bits in the target high word.
      constexpr unsigned int target_high_fraction_bits
        = float_ieee754_quad::MANTISSA_BITS - double_word_bits;
      // Zero fraction bits added when widening binary64 to binary128.
      constexpr unsigned int fraction_padding_bits
        = float_ieee754_quad::MANTISSA_BITS
          - float_ieee754_double::MANTISSA_BITS;
      // Left shift aligning the two high-word fraction fields.
      constexpr unsigned int high_fraction_shift
        = target_high_fraction_bits - source_high_fraction_bits;
      // Source low-word bits carried into the target low word.
      constexpr unsigned int low_fraction_carry_bits
        = single_word_bits - high_fraction_shift;
      // Mask selecting every stored binary64 exponent bit.
      constexpr std::uint32_t source_exponent_mask
        = (std::uint32_t{1} << float_ieee754_double::EXPONENT_BITS) - 1U;
      // Mask selecting the source high-word fraction bits.
      constexpr std::uint32_t source_high_fraction_mask
        = (std::uint32_t{1} << source_high_fraction_bits) - 1U;
      // Mask selecting the fraction bits carried to the low word.
      constexpr std::uint32_t low_fraction_carry_mask
        = (std::uint32_t{1} << low_fraction_carry_bits) - 1U;
      // Difference between the binary128 and binary64 exponent biases.
      constexpr int exponent_bias_adjustment
        = float_ieee754_quad::EXPONENT_BIAS
          - float_ieee754_double::EXPONENT_BIAS;
      for (dimension_type i = 0; i < size; i += 2) {
        const auto value = raw_value(point[i]);
        // The gate rejects unordered values and makes narrowing safe.
        if (!(value >= -maximum_quarter_grid_coordinate
              && value <= maximum_quarter_grid_coordinate)) {
          return false;
        }
        const double candidate = static_cast<double>(value);
        approximate[i] = std::round(quarter_grid_scale * candidate)
          * inverse_quarter_grid_scale;
        approximate[i ^ 1] = -approximate[i];
      }
      for (dimension_type i = 0; i < size; ++i) {
        for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
          if (i == j) {
            continue;
          }
          // Quarter-scaled coordinates have magnitude at most 2^52.
          // Their differences have magnitude at most 2^53, so this
          // subtraction is exact in binary64 under every FE mode.
          const double difference_value = approximate[j] - approximate[i];
          float_ieee754_double difference;
          std::memcpy(&difference, &difference_value, sizeof(difference));
          const std::uint32_t difference_high = difference.msp;
          const std::uint32_t difference_low = difference.lsp;
          const std::uint32_t exponent
            = (difference_high >> source_high_fraction_bits)
              & source_exponent_mask;
          std::uint64_t high = 0;
          std::uint64_t low = 0;
          if (((difference_high & ~float_ieee754_double::MSP_SGN_MASK) != 0)
              || (difference_low != 0)) {
            // Nonzero grid differences are normal, finite and >=1/4.
            // Refuse any other encoding rather than silently certify it.
            if ((exponent == 0) || (exponent == source_exponent_mask)) {
              return false;
            }
            // Widen exactly: rebias the normal exponent, preserve all
            // 52 fraction bits and fill the remaining 60 bits with zero.
            high = (std::uint64_t(difference_high
                                 & float_ieee754_double::MSP_SGN_MASK)
                    << single_word_bits)
              | (std::uint64_t(exponent + exponent_bias_adjustment)
                 << target_high_fraction_bits)
              | (std::uint64_t(difference_high & source_high_fraction_mask)
                 << high_fraction_shift)
              | (std::uint64_t(difference_low) >> low_fraction_carry_bits);
            low = std::uint64_t(difference_low & low_fraction_carry_mask)
              << fraction_padding_bits;
          }
          // Either signed zero above is normalized to the same zero.
          const auto& bound_value = raw_value(matrix_at(i, j));
          float_ieee754_quad bound;
          std::memcpy(&bound, &bound_value, sizeof(bound));
          const std::uint64_t bound_high = bound.msp;
          const std::uint64_t bound_low = bound.lsp;
          const std::uint64_t sign = float_ieee754_quad::MSP_SGN_MASK;
          const std::uint64_t magnitude = high & ~sign;
          const std::uint64_t bound_magnitude = bound_high & ~sign;
          // Both high-fraction and low-fraction NaNs must be rejected.
          // The two exact infinity encodings remain valid comparisons.
          if ((bound_magnitude > float_ieee754_quad::MSP_POS_INF)
              || ((bound_magnitude == float_ieee754_quad::MSP_POS_INF)
                  && (bound_low != 0))) {
            return false;
          }
          const bool negative = (high & sign) != 0;
          const bool bound_negative = ((bound_high & sign) != 0)
            && ((bound_magnitude != 0) || (bound_low != 0));
          if (negative != bound_negative) {
            if (!negative) {
              return false;
            }
          }
          else if (negative) {
            // Magnitude ordering reverses for two negative numbers.
            if (!((magnitude > bound_magnitude)
                  || ((magnitude == bound_magnitude) && (low > bound_low)))) {
              return false;
            }
          }
          else if (!((magnitude < bound_magnitude)
                     || ((magnitude == bound_magnitude) && (low < bound_low)))) {
            return false;
          }
          else {
            // Both values are nonnegative and the strict magnitude comparison succeeded.
          }
        }
      }
      return true;
    }
  }
#endif
  (void) point;
  return false;
}

/*! Certifies full affine dimension from a strict interior point.
    @satisfies PPL-SPEC-001153
*/
template <typename T>
bool
Octagonal_Shape<T>::native_interior_certificate() const {
  const dimension_type size = matrix.num_rows();
  // Missing or fixed unary bounds reject this candidate before
  // allocation.
  for (dimension_type i = 0; i < size; i += 2) {
    const N& first = matrix_at(i, i ^ 1);
    const N& second = matrix_at(i ^ 1, i);
    if (is_plus_infinity(first) || is_plus_infinity(second)
        || is_additive_inverse(first, second)) {
      return false;
    }
  }
  // Fourfold bounds and their differences must fit the signed 64-bit path.
  // Value-bit bound preserving signed 64-bit quarter-grid differences.
  constexpr int maximum_quarter_grid_integer_digits = 60;
  if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                && std::numeric_limits<coefficient_type_base>::is_bounded
                && std::numeric_limits<coefficient_type_base>::radix == 2
                && std::numeric_limits<coefficient_type_base>::digits
                     <= maximum_quarter_grid_integer_digits) {
    // A quarter-scaled point also represents fractional integer midpoints.
    // Bounds have at most 60 binary value bits, so differences and
    // fourfold bounds fit signed 64 bits even for unsigned coefficients.
    std::vector<std::int64_t> point(size);
    std::int64_t first = 0;
    std::int64_t second = 0;
    for (dimension_type i = 0; i < size; i += 2) {
      assign_r(first, matrix_at(i ^ 1, i), ROUND_NOT_NEEDED);
      assign_r(second, matrix_at(i, i ^ 1), ROUND_NOT_NEEDED);
      point[i] = first - second;
      point[i ^ 1] = -point[i];
    }
    for (dimension_type i = 0; i < size; ++i) {
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        const N& bound = matrix_at(i, j);
        if (i != j && !is_plus_infinity(bound)) {
          assign_r(first, bound, ROUND_NOT_NEEDED);
          if ((point[j] - point[i]) >= ((2 * 2) * first)) {
            return false;
          }
        }
      }
    }
    return true;
  }
  std::vector<N> point(size);
  for (dimension_type i = 0; i < size; i += 2) {
    // Rounding only chooses a candidate; the following strict inequalities
    // certify an actual coherent point independently of that rounding.
    sub_assign_r(point[i], matrix_at(i ^ 1, i), matrix_at(i, i ^ 1),
                 ROUND_UP);
    div_2exp_assign_r(point[i], point[i], 2, ROUND_UP);
    neg_assign_r(point[i ^ 1], point[i], ROUND_UP);
    if (is_plus_infinity(point[i]) || is_minus_infinity(point[i])
        || is_plus_infinity(point[i ^ 1]) || is_minus_infinity(point[i ^ 1])
        || !is_additive_inverse(point[i], point[i ^ 1])) {
      return false;
    }
  }
#if PPL_SUPPORTED_DOUBLE
  // -E> deliberate B.NOMAGICC :CANDIDATE_FLOAT_WIDTH The condition checks binary value-bit precision.
  if constexpr (std::is_floating_point<coefficient_type_base>::value
                && std::numeric_limits<coefficient_type_base>::is_iec559
                && std::numeric_limits<coefficient_type_base>::radix == 2
                && std::numeric_limits<coefficient_type_base>::digits > 64) { // -E> L:CANDIDATE_FLOAT_WIDTH
    if constexpr (std::is_same<typename Float<coefficient_type_base>::Binary,
                               float_ieee754_quad>::value
                  && std::is_same<typename Float<double>::Binary,
                                  float_ieee754_double>::value
                  && std::numeric_limits<double>::is_iec559
                  && std::numeric_limits<double>::radix == 2
                  && std::numeric_limits<double>::digits
                       == (static_cast<int>(float_ieee754_double::MANTISSA_BITS) + 1)
                  && sizeof(coefficient_type_base)
                       == sizeof(float_ieee754_quad)
                  && sizeof(double) == sizeof(float_ieee754_double)) {
      if (native_quarter_grid_certificate(point)) {
        return true;
      }
    }
  }
#endif
  if constexpr (std::is_floating_point<coefficient_type_base>::value
                && std::numeric_limits<coefficient_type_base>::is_iec559) {
    // Under strict floating semantics, every standard rounding mode is
    // monotone and fixes a representable bound: fl(difference)<b implies
    // the exact difference<b. Unordered comparisons cannot certify it.
    for (dimension_type i = 0; i < size; ++i) {
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        const N& bound = matrix_at(i, j);
        if (i != j
            && !(raw_value(point[j]) - raw_value(point[i])
                 < raw_value(bound))) {
          return false;
        }
      }
    }
    return true;
  }
  PPL_DIRTY_TEMP(N, difference);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      const N& bound = matrix_at(i, j);
      if ((i == j) || is_plus_infinity(bound)) {
        continue;
      }
      sub_assign_r(difference, point[j], point[i], ROUND_UP);
      if (is_plus_infinity(difference) || is_minus_infinity(difference)
          || !(difference < bound)) {
        return false;
      }
    }
  }
  // Coherence gives the identical strict test for each mirrored edge.
  return true;
}

/*! Certifies complete signed equality classes for affine analysis and reduction.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
bool
Octagonal_Shape<T>::native_affine_certificate(
  std::vector<dimension_type>* certified_leaders) const {
  const dimension_type size = matrix.num_rows();
  std::vector<dimension_type> leaders(size);
  for (dimension_type i = 0; i < size; ++i) {
    dimension_type leader = i;
    for (dimension_type j = 0; j < i; ++j) {
      const N& bound = matrix_at(i, j);
      const N& reverse = matrix_at(j, i);
      const bool finite = !is_plus_infinity(bound);
      if (finite != !is_plus_infinity(reverse)) {
        return false;
      }
      if (finite) {
        if (!is_additive_inverse(bound, reverse)) {
          return false;
        }
        if (leader == i) {
          // The first finite predecessor must be the complete class's
          // smallest member. Earlier infinite cells exclude earlier classes.
          if (leaders[j] != j) {
            return false;
          }
          leader = j;
        }
        else if (leaders[j] != leader) {
          return false;
        }
        else {
          // This finite predecessor already belongs to the selected zero-equivalence class.
        }
      }
      else if (leaders[j] == leader) {
        return false;
      }
      else {
        // The infinite bound separates this predecessor from the selected zero-equivalence
        // class.
      }
    }
    leaders[i] = leader;
  }
  dimension_type singular_classes = 0;
  for (dimension_type i = 0; i < size; ++i) {
    const dimension_type leader = leaders[i];
    // Coherence must pair whole classes, not just individual edges.
    if (leaders[i ^ 1] != leaders[leader ^ 1]) {
      return false;
    }
    if ((i == leader) && (leaders[i ^ 1] == leader)) {
      if (++singular_classes > 1) {
        return false;
      }
    }
  }
  // Nonemptiness makes all equality offsets consistent. Within each
  // complete class every path has its exact native endpoint bound;
  // between classes there is no finite constraint. At most one singular
  // class is exactly the legacy reduction invariant.
  if (certified_leaders != nullptr) {
    certified_leaders->swap(leaders);
  }
  return true;
}

/*! Certifies exact closure inequalities before selecting a reduced basis.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
bool
Octagonal_Shape<T>::native_exact_closure_certificate() const {
  // A downward approximation is sufficient for an exact triangle or
  // strong-coherence inequality. Infinity cannot certify a finite path,
  // including finite paths whose native addition overflows upward.
  const dimension_type size = matrix.num_rows();
  PPL_DIRTY_TEMP(N, path);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < size; ++j) {
      if (i == j) {
        continue;
      }
      const N& bound = matrix_at(i, j);
      const N& unary_i = matrix_at(i, i ^ 1);
      const N& unary_j = matrix_at(j ^ 1, j);
      if (!is_plus_infinity(unary_i) && !is_plus_infinity(unary_j)) {
        if (is_plus_infinity(bound)) {
          return false;
        }
        add_assign_r(path, unary_i, unary_j, ROUND_DOWN);
        div_2exp_assign_r(path, path, 1, ROUND_DOWN);
        if (is_plus_infinity(path) || is_minus_infinity(path)
            || (bound > path)) {
          return false;
        }
      }
      if constexpr (std::numeric_limits<coefficient_type_base>::is_exact
                    && !std::numeric_limits<coefficient_type_base>::is_bounded
                    && std::numeric_limits<coefficient_type_base>::is_integer) {
        // Exact unbounded integer closure satisfies triangle inequalities.
        // Integer half-sums still require the preceding certificate.
        continue;
      }
      for (dimension_type k = 0; k < size; ++k) {
        if ((k == i) || (k == j)) {
          continue;
        }
        const N& first = matrix_at(i, k);
        const N& second = matrix_at(k, j);
        if (is_plus_infinity(first) || is_plus_infinity(second)) {
          continue;
        }
        if (is_plus_infinity(bound)) {
          return false;
        }
        add_assign_r(path, first, second, ROUND_DOWN);
        if (is_plus_infinity(path) || is_minus_infinity(path)
            || (bound > path)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Finds exact tight-edge equality components for the represented real set.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
void
Octagonal_Shape<T>
::compute_rounded_affine_analysis(Rounded_Affine_Analysis& analysis) const {
  const dimension_type size = matrix.num_rows();
  analysis.native = true;
  std::vector<N>& potential = analysis.potential;
  potential.resize(size);
  for (dimension_type j = 0; j < size; ++j) {
    assign_r(potential[j], 0, ROUND_NOT_NEEDED);
    for (dimension_type i = 0; i < size; ++i) {
      min_assign(potential[j], matrix_at(i, j));
    }
    if (is_plus_infinity(potential[j]) || is_minus_infinity(potential[j])) {
      analysis.native = false;
    }
  }
  PPL_DIRTY_TEMP(N, difference);
  for (dimension_type i = 0; analysis.native && i < size; ++i) {
    for (dimension_type j = 0; j < size; ++j) {
      const N& bound = matrix_at(i, j);
      if ((i == j) || is_plus_infinity(bound)) {
        continue;
      }
      sub_assign_r(difference, potential[j], potential[i], ROUND_UP);
      if (is_plus_infinity(difference) || is_minus_infinity(difference)
          || (difference > bound)) {
        analysis.native = false;
        break;
      }
    }
  }
  if (!analysis.native) {
    using namespace Implementation::Shape_Congruence_Queries;
    const auto get_bound = [&](dimension_type i,
                               dimension_type j) -> const N& {
      return matrix_at(i, j);
    };
    Exact_Feasibility exact = exact_feasible_potential(size, get_bound);
    // The caller has closed the shape and certified nonemptiness.
    PPL_ASSERT(exact.feasible);
    analysis.exact_potential.swap(exact.potential);
  }

  // Feasibility makes all reduced edge weights nonnegative. The SCCs of
  // exactly tight edges identify fixed signed-node differences, including
  // zero cycles that rounded closure did not expose as opposite bounds.
  PPL_DIRTY_TEMP(N, sum);
  PPL_DIRTY_TEMP(mpq_class, edge);
  PPL_DIRTY_TEMP(mpq_class, offset);
  const auto tight = [&](dimension_type i, dimension_type j) {
    const N& bound = matrix_at(i, j);
    if ((i == j) || is_plus_infinity(bound)) {
      return false;
    }
    if (analysis.native) {
      // The exact sum is >= potential[j]. Upward rounding equals this
      // representable endpoint only when the exact sum also equals it.
      add_assign_r(sum, potential[i], bound, ROUND_UP);
      return sum == potential[j];
    }
    assign_r(edge, bound, ROUND_NOT_NEEDED);
    offset = analysis.exact_potential[j] - analysis.exact_potential[i];
    return edge == offset;
  };
  std::vector<bool> seen(size, false);
  std::vector<dimension_type> next(size, 0);
  std::vector<dimension_type> stack;
  std::vector<dimension_type> finish;
  stack.reserve(size);
  finish.reserve(size);
  for (dimension_type start = 0; start < size; ++start) {
    if (seen[start]) {
      continue;
    }
    seen[start] = true;
    stack.push_back(start);
    while (!stack.empty()) {
      const dimension_type i = stack.back();
      dimension_type j = next[i];
      while (j < size && (seen[j] || !tight(i, j))) {
        ++j;
      }
      if (j == size) {
        finish.push_back(i);
        stack.pop_back();
      }
      else {
        next[i] = j + 1;
        seen[j] = true;
        stack.push_back(j);
      }
    }
  }
  analysis.component.assign(size, size);
  for (dimension_type order = size; order-- > 0;) {
    const dimension_type start = finish[order];
    if (analysis.component[start] != size) {
      continue;
    }
    const dimension_type id = analysis.leaders.size();
    analysis.leaders.push_back(start);
    analysis.component[start] = id;
    stack.push_back(start);
    while (!stack.empty()) {
      const dimension_type i = stack.back();
      stack.pop_back();
      if (i < analysis.leaders[id]) {
        analysis.leaders[id] = i;
      }
      for (dimension_type j = 0; j < size; ++j) {
        if (analysis.component[j] == size && tight(j, i)) {
          analysis.component[j] = id;
          stack.push_back(j);
        }
      }
    }
  }
}

/*! Certifies independent complementary equality forests and their affine rank.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
bool
Octagonal_Shape<T>::native_affine_forest_certificate(
  Congruence_System* cgs, dimension_type& affine_dim,
  std::vector<Bit_Row>* non_redundant) const {
  return native_affine_forest_certificate_impl(cgs, affine_dim, non_redundant);
}

template <typename T>
template <typename Redundancy>
bool
Octagonal_Shape<T>::native_affine_forest_certificate_impl(
  Congruence_System* cgs, dimension_type& affine_dim,
  Redundancy* non_redundant) const {
  const dimension_type size = matrix.num_rows();
  // This shortcut handles nonsingular components only. Fixed coordinates
  // and cross-component inequalities retain the general tight-edge analysis.
  for (dimension_type i = 0; i < size; ++i) {
    if (!is_plus_infinity(matrix_at(i, i ^ 1))) {
      return false;
    }
  }
  const bool need_parent = (cgs != nullptr) || (non_redundant != nullptr);
  std::vector<dimension_type> parent(need_parent ? size : 0);
  std::vector<dimension_type> leaders(size);
  for (dimension_type i = 0; i < size; ++i) {
    leaders[i] = i;
    if (need_parent) {
      parent[i] = i;
    }
    for (dimension_type j = 0; j < i; ++j) {
      const N& bound = matrix_at(i, j);
      if (!is_plus_infinity(bound)
          && is_additive_inverse(bound, matrix_at(j, i))) {
        if (need_parent) {
          parent[i] = j;
        }
        leaders[i] = leaders[j];
        break;
      }
    }
  }
  dimension_type free_components = 0;
  for (dimension_type i = 0; i < size; ++i) {
    const dimension_type leader = leaders[i];
    const dimension_type mate = leaders[i ^ 1];
    if ((mate == leader) || (mate != leaders[leader ^ 1])) {
      return false;
    }
    if ((i == leader) && (leader < mate)) {
      ++free_components;
    }
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (i != j && !is_plus_infinity(matrix_at(i, j))
          && leader != leaders[j]) {
        return false;
      }
    }
  }
  // Each parent is an actual native equality. All remaining constraints
  // stay within its component and nonemptiness proves their consistency.
  // Emit one forest per complementary pair, using original edge offsets.
  if (cgs != nullptr) {
    PPL_DIRTY_TEMP_COEFFICIENT(numer);
    PPL_DIRTY_TEMP_COEFFICIENT(denom);
    for (dimension_type i = 0; i < size; ++i) {
      const dimension_type predecessor = parent[i];
      if ((i == predecessor) || (leaders[i] > leaders[i ^ 1])) {
        continue;
      }
      numer_denom(matrix_at(i, predecessor), numer, denom);
      Linear_Expression equation = denom * Variable(predecessor / 2);
      if ((predecessor % 2) != 0) {
        equation = -equation;
      }
      if ((i % 2) == 0) {
        equation -= denom * Variable(i / 2);
      }
      else {
        equation += denom * Variable(i / 2);
      }
      cgs->insert(equation == numer);
    }
  }
  if (non_redundant != nullptr) {
    Redundancy selected(size);
    for (dimension_type i = 0; i < size; ++i) {
      if ((parent[i] != i) && (leaders[i] < leaders[i ^ 1])) {
        // Both physical bounds are original inverse directions of one
        // independent tree equality; each is necessary after the cut.
        selected[i].set(parent[i]);
        selected[i ^ 1].set(parent[i] ^ 1);
      }
    }
    non_redundant->swap(selected);
  }
  affine_dim = free_components;
  return true;
}

/*! Computes the affine dimension and optional equality basis of rounded bounds.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
dimension_type
Octagonal_Shape<T>::rounded_affine_hull(Congruence_System* cgs) const {
  strong_closure_assign();
  if (marked_empty()) {
    if (cgs != nullptr) {
      cgs->insert(Congruence::zero_dim_false());
    }
    return 0;
  }
  if (space_dim == 0) {
    return 0;
  }
  // Strictly positive finite bounds make the origin an interior point.
  bool origin_interior = true;
  for (dimension_type i = 0; (i < (2 * space_dim)) && origin_interior; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      const N& bound = matrix_at(i, j);
      // -E> deliberate B.NOMAGICC :COMPARISON_WORD_WIDTH The condition checks binary value-bit precision.
      if constexpr (std::is_floating_point<coefficient_type_base>::value
                    && std::numeric_limits<coefficient_type_base>::is_iec559
                    && std::numeric_limits<coefficient_type_base>::digits
                         <= 64) { // -E> L:COMPARISON_WORD_WIDTH
        // Primitive IEEE comparison accepts +infinity without invoking
        // Checked_Number's mixed-policy comparison preconditions.
        if (i != j && !(raw_value(bound) > 0)) {
          origin_interior = false;
          break;
        }
      }
      else if (i != j && !is_plus_infinity(bound) && !(bound > 0)) {
        origin_interior = false;
        break;
      }
      else {
        // This diagonal, positive bound or plus infinity does not exclude an interior origin.
      }
    }
  }
  if (origin_interior) {
    return space_dim;
  }
  if (native_interior_certificate()) {
    return space_dim;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(numer);
  PPL_DIRTY_TEMP_COEFFICIENT(denom);
  if (native_box_certificate()) {
    dimension_type free_coordinates = space_dim;
    for (dimension_type i = 0; i < (2 * space_dim); i += 2) {
      if (is_additive_inverse(matrix_at(i, i + 1), matrix_at(i + 1, i))) {
        --free_coordinates;
        if (cgs != nullptr) {
          numer_denom(matrix_at(i + 1, i), numer, denom);
          denom *= 2;
          cgs->insert(denom * Variable(i / 2) == numer);
        }
      }
    }
    return free_coordinates;
  }
  dimension_type forest_dimension;
  if (native_affine_forest_certificate(cgs, forest_dimension)) {
    return forest_dimension;
  }
  std::vector<dimension_type> leaders;
  if (native_affine_certificate(&leaders)) {
    dimension_type free_coordinates = 0;
    for (dimension_type i = 0; i < (2 * space_dim); i += 2) {
      const dimension_type leader = leaders[i];
      if ((leader == i) && (leaders[i + 1] == (i + 1))) {
        ++free_coordinates;
      }
      if (cgs == nullptr) {
        continue;
      }
      if (leader == leaders[i + 1]) {
        numer_denom(matrix_at(i + 1, i), numer, denom);
        denom *= 2;
        cgs->insert(denom * Variable(i / 2) == numer);
      }
      else if (leader != i) {
        numer_denom(matrix_at(i, leader), numer, denom);
        if ((leader % 2) == 0) {
          cgs->insert(denom * Variable(leader / 2)
                      - denom * Variable(i / 2) == numer);
        }
        else {
          cgs->insert(denom * Variable(leader / 2)
                      + denom * Variable(i / 2) + numer == 0);
        }
      }
      else {
        // This coordinate leads a free class, so no affine equality needs to be emitted.
      }
    }
    return free_coordinates;
  }
  Rounded_Affine_Analysis analysis;
  compute_rounded_affine_analysis(analysis);
  const std::vector<dimension_type>& component = analysis.component;
  dimension_type free_coordinates = 0;
  PPL_DIRTY_TEMP(mpq_class, offset);
  PPL_DIRTY_TEMP(mpq_class, term);
  const auto difference = [&](dimension_type i, dimension_type j) {
    // Obtain the exact affine offset from the certified potential, converting
    // the native certificate only when that representation was selected.
    if (analysis.native) {
      assign_r(offset, analysis.potential[i], ROUND_NOT_NEEDED);
      assign_r(term, analysis.potential[j], ROUND_NOT_NEEDED);
      offset -= term;
    }
    else {
      offset = analysis.exact_potential[i] - analysis.exact_potential[j];
    }
  };
  for (dimension_type i = 0; i < (2 * space_dim); i += 2) {
    const dimension_type c = component[i];
    if (c == component[i + 1]) {
      // Multiple distinct singular components are possible after rounded
      // closure. Each fixes its own original coordinates independently.
      if (cgs != nullptr) {
        difference(i, i + 1);
        offset /= 2;
        numer_denom(offset, numer, denom);
        cgs->insert(denom * Variable(i / 2) == numer);
      }
      continue;
    }
    const dimension_type leader = analysis.leaders[c];
    if ((leader / 2) == (i / 2)) {
      ++free_coordinates;
      continue;
    }
    if (cgs != nullptr) {
      difference(i, leader);
      numer_denom(offset, numer, denom);
      Linear_Expression expr = denom * Variable(i / 2);
      if ((leader % 2) == 0) {
        expr -= denom * Variable(leader / 2);
      }
      else {
        expr += denom * Variable(leader / 2);
      }
      cgs->insert(expr == numer);
    }
  }
  return free_coordinates;
}

/*! Tests exact implication from retained coherent rows before redundancy deletion.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
template <typename Redundancy>
bool
Octagonal_Shape<T>::rounded_entry_implied(
  const Redundancy& retained, const std::vector<mpq_class>& potential,
  dimension_type source, dimension_type target,
  const Octagonal_Shape* context) const {
  const dimension_type size = matrix.num_rows();
  const auto kept = [&](dimension_type i, dimension_type j) {
    if (j < OR_Matrix<N>::row_size(i)) {
      return retained[i][j];
    }
    return retained[j ^ 1][i ^ 1];
  };
  const auto get_bound = [&](dimension_type i, dimension_type j) -> const N& {
    // Read the graph formed by retained receiver edges and contextual edges.
    // An omitted receiver bound must not re-enter through its stronger cached value.
    const N& own = matrix_at(i, j);
    if (context != nullptr) {
      const N& contextual = context->matrix_at(i, j);
      if (!kept(i, j) || (contextual < own)) {
        return contextual;
      }
    }
    return own;
  };
  const auto have_edge = [&](dimension_type i, dimension_type j) {
    return i != j && (kept(i, j) || (context != nullptr))
      && !is_plus_infinity(get_bound(i, j));
  };
  std::vector<mpq_class> distance(size);
  std::vector<mpq_class> key(size);
  std::vector<bool> finite(size);
  std::vector<bool> settled(size);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  /*
    Computes exact paths over the retained graph using a feasible potential.

    Orders vertices by distance minus potential so reduced edge costs are
    nonnegative. Reuses workspace for the two source searches needed by the
    strong-coherence implication test.
  */
  const auto shortest_paths = [&](dimension_type from) {
    std::fill(finite.begin(), finite.end(), false);
    std::fill(settled.begin(), settled.end(), false);
    finite[from] = true;
    distance[from] = 0;
    key[from] = -potential[from];
    for (dimension_type step = 0; step < size; ++step) {
      dimension_type best = size;
      for (dimension_type i = 0; i < size; ++i) {
        if (finite[i] && !settled[i]
            && ((best == size) || (key[i] < key[best]))) {
          best = i;
        }
      }
      if (best == size) {
        break;
      }
      settled[best] = true;
      for (dimension_type j = 0; j < size; ++j) {
        if (settled[j] || !have_edge(best, j)) {
          continue;
        }
        assign_r(candidate, get_bound(best, j), ROUND_NOT_NEEDED);
        candidate += distance[best];
        if (!finite[j] || (candidate < distance[j])) {
          finite[j] = true;
          distance[j] = candidate;
          // Feasible potentials make reduced weights nonnegative. The
          // key d-h orders actual distances without reweighting each edge.
          key[j] = candidate - potential[j];
        }
      }
    }
  };
  PPL_DIRTY_TEMP(mpq_class, bound);
  PPL_DIRTY_TEMP(mpq_class, unary);
  assign_r(bound, matrix_at(source, target), ROUND_NOT_NEEDED);
  shortest_paths(source);
  if (finite[target]) {
    if (distance[target] <= bound) {
      return true;
    }
  }
  if (!finite[source ^ 1]) {
    return false;
  }
  unary = distance[source ^ 1];
  const dimension_type coherent_target = target ^ 1;
  shortest_paths(coherent_target);
  if (!finite[target]) {
    return false;
  }
  candidate = distance[target] + unary;
  bound *= 2;
  return candidate <= bound;
}

/*! Selects an irredundant defining subset using exact implication tests.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
template <typename Redundancy>
void
Octagonal_Shape<T>::compute_rounded_non_redundant_entries(
  Redundancy& retained) const {
  const dimension_type size = matrix.num_rows();
  retained.resize(size);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (i != j && !is_plus_infinity(matrix[i][j])) {
        retained[i].set(j);
      }
    }
  }
  using namespace Implementation::Shape_Congruence_Queries;
  const auto get_bound = [&](dimension_type i,
                             dimension_type j) -> const N& {
    return matrix_at(i, j);
  };
  Exact_Feasibility exact = exact_feasible_potential(size, get_bound);
  PPL_ASSERT(exact.feasible);
  // A bound indispensable at its turn remains indispensable after
  // deleting other bounds. Greedy certified deletion is irredundant.
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (retained[i][j]) {
        retained[i].clear(j);
        if (!rounded_entry_implied(retained, exact.potential, i, j, nullptr)) {
          retained[i].set(j);
        }
      }
    }
  }
}

template <typename T>
bool
Octagonal_Shape<T>::is_rounded_reduction_valid(
  std::vector<Bit_Row> retained) const {
  // Check the retained graph's indispensability one edge at a time: a retained
  // edge must not be implied after removal, whereas an omitted edge must still
  // be implied by the retained constraints.
  using namespace Implementation::Shape_Congruence_Queries;
  const dimension_type size = matrix.num_rows();
  const auto get_bound = [&](dimension_type i,
                             dimension_type j) -> const N& {
    return matrix_at(i, j);
  };
  Exact_Feasibility exact = exact_feasible_potential(size, get_bound);
  if (!exact.feasible) {
    return false;
  }
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if ((i == j) || is_plus_infinity(matrix[i][j])) {
        continue;
      }
      // Remove the edge for the implication test in both cases. Equality of
      // keep and implied means either a redundant kept edge or a missing bound.
      const bool keep = retained[i][j];
      retained[i].clear(j);
      const bool implied =
        rounded_entry_implied(retained, exact.potential, i, j, nullptr);
      if (keep) {
        retained[i].set(j);
      }
      if (keep == implied) {
        return false;
      }
    }
  }
  return true;
}

/*! Preserves a context meet while simplifying rounded octagonal bounds.
    @satisfies PPL-SPEC-001176
*/
template <typename T>
bool
Octagonal_Shape<T>::rounded_simplify_using_context_assign(
  const Octagonal_Shape& context, const bool box) {
  Octagonal_Shape target(*this);
  target.intersection_assign(context);
  const bool intersects = !target.is_empty();
  if (box) {
    // Every binary bound of this shape follows from its unary bounds.
    // Drop a unary bound only when the context's own cell implies it.
    // This preserves the meet even if the context is not itself a box.
    for (dimension_type i = 0; i < matrix.num_rows(); ++i) {
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        if ((j != (i ^ 1)) || (matrix[i][j] >= context.matrix[i][j])) {
          assign_r(matrix[i][j], PLUS_INFINITY, ROUND_NOT_NEEDED);
        }
      }
    }
    reset_strongly_closed();
    return intersects;
  }
  if (!intersects) {
    // Keeping the original shape preserves its empty intersection.
    return false;
  }
  using namespace Implementation::Shape_Congruence_Queries;
  const dimension_type size = matrix.num_rows();
  const auto get_bound = [&](dimension_type i,
                             dimension_type j) -> const N& {
    return target.matrix_at(i, j);
  };
  Exact_Feasibility exact = exact_feasible_potential(size, get_bound);
  PPL_ASSERT(exact.feasible);
  std::vector<Bit_Row> retained;
  non_redundant_matrix_entries(retained);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (retained[i][j]) {
        retained[i].clear(j);
        if (context.matrix[i][j] > matrix[i][j]
            && !rounded_entry_implied(retained, exact.potential, i, j,
                                      &context)) {
          retained[i].set(j);
        }
      }
    }
  }
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (!retained[i][j]) {
        assign_r(matrix[i][j], PLUS_INFINITY, ROUND_NOT_NEEDED);
      }
    }
  }
  reset_strongly_closed();
  return true;
}

/*!
    @satisfies PPL-SPEC-001153
*/
template <typename T>
dimension_type
Octagonal_Shape<T>::affine_dimension() const {
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    return rounded_affine_hull(nullptr);
  }
  const dimension_type n_rows = matrix.num_rows();
  // A zero-space-dim shape always has affine dimension zero.
  if (n_rows == 0) {
    return 0;
  }

  // Strong closure is necessary to detect emptiness
  // and all (possibly implicit) equalities.
  strong_closure_assign();
  if (marked_empty()) {
    return 0;
  }

  // The vector `leaders' is used to represent non-singular
  // equivalence classes:
  // `leaders[i] == i' if and only if `i' is the leader of its
  // equivalence class (i.e., the minimum index in the class).
  std::vector<dimension_type> leaders;
  compute_leaders(leaders);

  // Due to the splitting of variables, the affine dimension is the
  // number of non-singular positive zero-equivalence classes.
  dimension_type affine_dim = 0;
  for (dimension_type i = 0; i < n_rows; i += 2) {
    // Note: disregard the singular equivalence class.
    if ((leaders[i] == i) && (leaders[i + 1] == (i + 1))) {
      ++affine_dim;
    }
  }

  return affine_dim;
}

/*!
    @satisfies PPL-SPEC-001154
*/
template <typename T>
Congruence_System
Octagonal_Shape<T>::minimized_congruences() const {
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    Congruence_System cgs(space_dim);
    rounded_affine_hull(&cgs);
    return cgs;
  }
  // Strong closure is necessary to detect emptiness
  // and all (possibly implicit) equalities.
  strong_closure_assign();
  Congruence_System cgs(space_dim);

  if (space_dim == 0) {
    if (marked_empty()) {
      cgs = Congruence_System::zero_dim_empty();
    }
    return cgs;
  }

  if (marked_empty()) {
    cgs.insert(Congruence::zero_dim_false());
    return cgs;
  }

  // The vector `leaders' is used to represent equivalence classes:
  // `leaders[i] == i' if and only if `i' is the leader of its
  // equivalence class (i.e., the minimum index in the class).
  std::vector<dimension_type> leaders;
  compute_leaders(leaders);

  PPL_DIRTY_TEMP_COEFFICIENT(numer);
  PPL_DIRTY_TEMP_COEFFICIENT(denom);
  for (dimension_type i = 0, i_end = 2*space_dim; i != i_end; i += 2) {
    const dimension_type lead_i = leaders[i];
    if (i == lead_i) {
      if (leaders[i + 1] == i) {
        // `i' is the leader of the singular equivalence class.
        goto singular;
      }
      else {
        // `i' is the leader of a non-singular equivalence class.
        continue;
      }
    }
    else {
      // `i' is not a leader.
      if (leaders[i + 1] == lead_i) {
        // `i' belongs to the singular equivalence class.
        goto singular;
      }
      else {
        // `i' does not belong to the singular equivalence class.
        goto non_singular;
      }
    }

  singular:
    // `i' belongs to the singular equivalence class:
    // we have a unary equality constraint.
    {
      const Variable x(i/2);
      const auto m_ii = matrix[i + 1];
      const N& c_ii_i = m_ii[i];
#ifndef NDEBUG
      const auto m_i = matrix[i];
      const N& c_i_ii = m_i[i + 1];
      PPL_ASSERT(is_additive_inverse(c_i_ii, c_ii_i));
#endif
      numer_denom(c_ii_i, numer, denom);
      denom *= 2;
      cgs.insert(denom*x == numer);
    }
    continue;

  non_singular:
    // `i' does not belong to the singular equivalence class.
    // we have a binary equality constraint.
    {
      const auto m_i = matrix[i];
      const N& c_i_li = m_i[lead_i];
#ifndef NDEBUG
      using namespace Implementation::Octagonal_Shapes;
      const auto m_ii = matrix[i + 1];
      const N& c_ii_lii = m_ii[coherent_index(lead_i)];
      PPL_ASSERT(is_additive_inverse(c_ii_lii, c_i_li));
#endif
      const Variable x(lead_i/2);
      const Variable y(i/2);
      numer_denom(c_i_li, numer, denom);
      if ((lead_i % 2) == 0) {
        cgs.insert(denom*x - denom*y == numer);
      }
      else {
        cgs.insert(denom*x + denom*y + numer == 0);
      }
    }
    continue;
  }
  return cgs;
}

/*! \brief Concatenates entry Cartesian values in operand order.
    @satisfies PPL-SPEC-001181

  \param y
  The octagonal shape operand.
*/
template <typename T>
void
Octagonal_Shape<T>::concatenate_assign(const Octagonal_Shape& y) {
  check_space_dimension_overflow(y.space_dim, max_space_dimension() - space_dim,
                                 "PPL::Octagonal_Shape::",
                                 "concatenate_assign(y)",
                                 "concatenation exceeds the maximum "
                                 "allowed space dimension");
  // If `y' is an empty 0-dim space octagon, let `*this' become empty.
  // If `y' is an universal 0-dim space octagon, we simply return.
  if (y.space_dim == 0) {
    if (y.marked_empty()) {
      set_empty();
    }
    return;
  }

  // If `*this' is an empty 0-dim space octagon, then it is sufficient
  // to adjust the dimension of the vector space.
  if (space_dim == 0 && marked_empty()) {
    add_space_dimensions_and_embed(y.space_dim);
    return;
  }

  if (y.marked_empty()) {
    add_space_dimensions_and_embed(y.space_dim);
    set_empty();
    return;
  }

  // This is the old number of rows in the matrix. It is equal to
  // the first index of columns to change.
  dimension_type old_num_rows = matrix.num_rows();
  // First we increase the space dimension of `*this' by adding
  // `y.space_dimension()' new dimensions.
  // The matrix for the new octagon is obtained
  // by leaving the old system of constraints in the upper left-hand side
  // (where they are at the present) and placing the constraints of `y' in the
  // lower right-hand side.
  add_space_dimensions_and_embed(y.space_dim);
  typename OR_Matrix<N>::const_element_iterator
    y_it = y.matrix.element_begin();
  for (auto i = matrix.row_begin() + old_num_rows,
         matrix_row_end = matrix.row_end();
       i != matrix_row_end; ++i) {
    typename OR_Matrix<N>::row_reference_type r = *i;
    dimension_type rs_i = i.row_size();
    for (dimension_type j = old_num_rows; j < rs_i; ++j, ++y_it) {
      r[j] = *y_it;
    }
  }

  // The concatenation does not preserve the closure.
  if (marked_strongly_closed()) {
    reset_strongly_closed();
  }
  PPL_ASSERT(OK());
}

/*!
    @satisfies PPL-SPEC-001156
*/
template <typename T>
bool
Octagonal_Shape<T>::contains(const Octagonal_Shape& y) const {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("contains(y)", y);
  }
  if (this == &y) {
    return true;
  }

  if (space_dim == 0) {
    // The zero-dimensional empty octagon only contains another
    // zero-dimensional empty octagon.
    // The zero-dimensional universe octagon contains any other
    // zero-dimensional octagon.
    return marked_empty() ? y.marked_empty() : true;
  }

  // `y' needs to be transitively closed.
  y.strong_closure_assign();
  // An empty octagon is in any other dimension-compatible octagons.
  if (y.marked_empty()) {
    return true;
  }

  // If `*this' is empty it can not contain `y' (which is not empty).
  if (is_empty()) {
    return false;
  }

  // A tighter stored bound in y proves the corresponding implication.
  // A weaker rounded bound can still hide a tighter exact support.
  for (dimension_type i = 0, size = matrix.num_rows(); i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (matrix[i][j] < y.matrix[i][j]) {
        if constexpr (!std::numeric_limits<T>::is_exact
                      || std::numeric_limits<T>::is_bounded) {
          return contains_with_exact_supports(y, i, j);
        }
        // For unbounded integer bounds the only rounding is the final
        // half-sum ceiling, which cannot cross an integer receiver bound.
        return false;
      }
    }
  }
  return true;
}

/*! @satisfies PPL-SPEC-001156 */
template <typename T>
bool
Octagonal_Shape<T>::contains_with_exact_supports(
  const Octagonal_Shape& y, dimension_type first_row,
  dimension_type first_column) const {
  using namespace Implementation::Shape_Congruence_Queries;
  using Implementation::Octagonal_Shapes::coherent_index;
  const dimension_type size = matrix.num_rows();
  const auto inner_bound = [&](dimension_type i, dimension_type j) -> const N& {
    return y.matrix_at(i, j);
  };
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  PPL_DIRTY_TEMP(mpq_class, bound);
  const auto feasible = exact_feasible_potential(size, inner_bound, weight,
                                                 candidate);
  if (!feasible.feasible) {
    return true;
  }
  const auto paths_from = [&](dimension_type i) {
    return exact_shortest_paths(size, inner_bound, feasible.potential, i,
                                weight, candidate);
  };
  // Keep one path row and cache only the opposite-node distances needed
  // for the exact strong-coherence alternative.
  std::vector<bool> unary_known(size, false);
  Exact_Distances unary{std::vector<mpq_class>(size), std::vector<bool>(size)};
  for (dimension_type i = first_row; i < size; ++i) {
    const dimension_type ci = coherent_index(i);
    Exact_Distances paths;
    bool have_paths = false;
    const dimension_type start = (i == first_row) ? first_column : 0;
    for (dimension_type j = start; j < OR_Matrix<N>::row_size(i); ++j) {
      if (!(matrix[i][j] < y.matrix[i][j])) {
        continue;
      }
      if (!have_paths) {
        paths = paths_from(i);
        have_paths = true;
      }
      assign_r(bound, matrix[i][j], ROUND_NOT_NEEDED);
      if (paths.reached[j] && paths.value[j] <= bound) {
        continue;
      }
      if (!paths.reached[ci]) {
        return false;
      }
      const dimension_type cj = coherent_index(j);
      if (!unary_known[cj]) {
        auto opposite = paths_from(cj);
        unary_known[cj] = true;
        unary.reached[cj] = opposite.reached[j];
        if (unary.reached[cj]) {
          unary.value[cj].swap(opposite.value[j]);
        }
      }
      // The exact support is min(d(i,j), (d(i,ci) + d(cj,j))/2).
      if (!unary.reached[cj] || paths.value[ci] + unary.value[cj] > 2*bound) {
        return false;
      }
    }
  }
  return true;
}

/*! \brief Returns whether the represented real sets are disjoint.

  Opposing signed bounds provide a quick sufficient test. Otherwise, a native
  potential or exact rational negative-cycle detection decides feasibility of
  the combined coherent graph. Feasibility concerns real coordinates,
  including half-integral points when bounds are integral.

  @satisfies PPL-SPEC-001156

  \param y
  The octagonal shape operand.
  \return
  Whether the represented real sets are disjoint.
*/
template <typename T>
bool
Octagonal_Shape<T>::is_disjoint_from(const Octagonal_Shape& y) const {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("is_disjoint_from(y)", y);
  }

  // If one Octagonal_Shape is empty, the Octagonal_Shapes are disjoint.
  strong_closure_assign();
  if (marked_empty()) {
    return true;
  }
  y.strong_closure_assign();
  if (y.marked_empty()) {
    return true;
  }

  // Opposing signed bounds can prove disjointness directly. Other
  // inconsistent cycles can use bounds from both octagons.

  const dimension_type n_rows = matrix.num_rows();

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const row_iterator m_end = matrix.row_end();

  const row_iterator y_begin = y.matrix.row_begin();

  PPL_DIRTY_TEMP(N, neg_y_ci_cj);
  for (auto i_iter = m_begin; i_iter != m_end; ++i_iter) {
    using namespace Implementation::Octagonal_Shapes;
    const dimension_type i = i_iter.index();
    const dimension_type ci = coherent_index(i);
    const dimension_type rs_i = i_iter.row_size();
    row_reference m_i = *i_iter;
    for (dimension_type j = 0; j < n_rows; ++j) {
      const dimension_type cj = coherent_index(j);
      row_reference m_cj = *(m_begin + cj);
      const N& m_i_j = (j < rs_i) ? m_i[j] : m_cj[ci];
      row_reference y_ci = *(y_begin + ci);
      row_reference y_j = *(y_begin + j);
      const N& y_ci_cj = (j < rs_i) ? y_ci[cj] : y_j[i];
      neg_assign_r(neg_y_ci_cj, y_ci_cj, ROUND_UP);
      if (m_i_j < neg_y_ci_cj) {
        return true;
      }
    }
  }
  if (space_dim == 0) {
    return false;
  }
  using namespace Implementation::Shape_Congruence_Queries;
  const auto get_bound = [&](dimension_type i, dimension_type j) -> const N& {
    // Intersection conjoins both coherent graphs, so their smaller bound supplies
    // each edge of the exact feasibility test.
    const N& x_bound = matrix_at(i, j);
    const N& y_bound = y.matrix_at(i, j);
    return (x_bound < y_bound) ? x_bound : y_bound;
  };
  if (has_feasible_potential<N>(n_rows, get_bound)) {
    return false;
  }
  return !exact_feasible_potential(n_rows, get_bound).feasible;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
bool
Octagonal_Shape<T>::is_universe() const {
  // An empty octagon is not universe.
  if (marked_empty()) {
    return false;
  }

  // If the octagon is non-empty and zero-dimensional,
  // then it is necessarily the universe octagon.
  if (space_dim == 0) {
    return true;
  }

  // An universe octagon can only contains trivial  constraints.
  for (const auto& element :
       std::ranges::subrange(matrix.element_begin(), matrix.element_end())) {
    if (!is_plus_infinity(element)) {
      return false;
    }
  }
  return true;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
bool
Octagonal_Shape<T>::is_bounded() const {
  strong_closure_assign();
  // A zero-dimensional or empty octagon is bounded.
  if (marked_empty() || (space_dim == 0)) {
    return true;
  }

  if constexpr (std::numeric_limits<coefficient_type_base>::is_bounded) {
    const dimension_type size = matrix.num_rows();
    for (dimension_type i = 0; i < size; ++i) {
      if (!is_plus_infinity(matrix[i][i ^ 1])) {
        continue;
      }
      bool has_successor = false;
      for (dimension_type j = 0; j < size; ++j) {
        if ((i != j) && (j != (i ^ 1))
            && !is_plus_infinity(matrix_at(i, j))) {
          has_successor = true;
          break;
        }
      }
      if (!has_successor) {
        // An isolated signed node cannot reach its opposite.
        return false;
      }
      // Finite unary bounds already prove boundedness. Otherwise, the
      // recession graph is bounded exactly when each signed coordinate
      // shares a strongly connected component with its opposite.
      // Normalization above has already certified nonemptiness.
      struct State {
        dimension_type number;
        dimension_type low;
        dimension_type next;
        dimension_type parent;
        dimension_type stack_entry;
        bool active;
      };
      // The stack_entry fields provide an independent stack in the same
      // allocation; no bound values or adjacency lists are copied.
      std::vector<State> work(size, {size, size, 0, size, 0, false});
      dimension_type next_number = 0;
      dimension_type stack_size = 0;
      for (dimension_type start = 0; start < size; ++start) {
        if (work[start].number != size) {
          continue;
        }
        dimension_type current = start;
        work[start].low = next_number++;
        work[start].number = work[start].low;
        work[start].active = true;
        work[stack_size++].stack_entry = start;
        while (current != size) {
          State& state = work[current];
          dimension_type child = size;
          while (state.next < size) {
            const dimension_type target = state.next++;
            if ((target == current)
                || is_plus_infinity(matrix_at(current, target))) {
              continue;
            }
            if (work[target].number == size) {
              child = target;
              break;
            }
            if (work[target].active && state.low > work[target].number) {
              state.low = work[target].number;
            }
          }
          if (child != size) {
            State& descendant = work[child];
            descendant.parent = current;
            descendant.low = next_number++;
            descendant.number = descendant.low;
            descendant.active = true;
            work[stack_size++].stack_entry = child;
            current = child;
            continue;
          }
          const dimension_type parent = state.parent;
          if (state.low == state.number) {
            dimension_type begin = stack_size;
            dimension_type member;
            do {
              member = work[--begin].stack_entry;
              work[member].active = false;
              // Once emitted, low identifies the completed component.
              work[member].low = state.number;
            } while (member != current);
            for (dimension_type k = begin; k < stack_size; ++k) {
              const State& opposite = work[work[k].stack_entry ^ 1];
              if (opposite.active || (opposite.low != state.number)) {
                return false;
              }
            }
            stack_size = begin;
          }
          if (parent != size && work[parent].low > state.low) {
            work[parent].low = state.low;
          }
          current = parent;
        }
      }
      return true;
    }
    return true;
  }

  // With unbounded arithmetic, closure exposes every finite bound.
  for (auto i = matrix.row_begin(),
         matrix_row_end = matrix.row_end(); i != matrix_row_end; ++i) {
    typename OR_Matrix<N>::const_row_reference_type x_i = *i;
    const dimension_type i_index = i.index();
    for (dimension_type j = i.row_size(); j-- > 0; ) {
      if (i_index != j) {
        if (is_plus_infinity(x_i[j])) {
          return false;
        }
      }
    }
  }

  return true;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
bool
Octagonal_Shape<T>::contains_integer_point() const {
  // Force strong closure.
  if (is_empty()) {
    return false;
  }
  if (space_dim == 0) {
    return true;
  }
  // A strongly closed and consistent Octagonal_Shape defined by
  // integer constraints can only be empty due to tight coherence.
  if (std::numeric_limits<T>::is_integer) {
    return !tight_coherence_would_make_empty();
  }

  // Build an integer Octagonal_Shape oct_z with bounds at least as
  // tight as those in *this and then recheck for emptiness, also
  // exploiting tight-coherence.
  Octagonal_Shape<mpz_class> oct_z(space_dim);
  oct_z.reset_strongly_closed();

  bool all_integers = true;

  typename OR_Matrix<N>::const_element_iterator x_i = matrix.element_begin();
  for (auto z_i = oct_z.matrix.element_begin(),
         z_end = oct_z.matrix.element_end();
       z_i != z_end; ++z_i, ++x_i) {
    const N& d = *x_i;
    if (is_plus_infinity(d)) {
      continue;
    }
    if (is_integer(d)) {
      assign_r(*z_i, d, ROUND_NOT_NEEDED);
    }
    else {
      all_integers = false;
      assign_r(*z_i, d, ROUND_DOWN);
    }
  }
  // Restore strong closure.
  if (all_integers) {
    // oct_z unchanged, so it is still strongly closed.
    oct_z.set_strongly_closed();
  }
  else {
    // oct_z changed: recompute strong closure.
    oct_z.strong_closure_assign();
    if (oct_z.marked_empty()) {
      return false;
    }
  }
  return !oct_z.tight_coherence_would_make_empty();
}

/*!
    @satisfies PPL-SPEC-001161
*/
template <typename T>
bool
Octagonal_Shape<T>::frequency(const Linear_Expression& expr,
                              Coefficient& freq_n, Coefficient& freq_d,
                              Coefficient& val_n, Coefficient& val_d) const {
  // The dimension of `expr' must be at most the dimension of *this.
  if (space_dim < expr.space_dimension()) {
    throw_dimension_incompatible("frequency(e, ...)", "e", expr);
  }

  // Check if `expr' has a constant value.
  // If it is constant, set the frequency `freq_n' to 0
  // and return true. Otherwise the values for \p expr
  // are not discrete so return false.

  // Space dimension is 0: if empty, then return false;
  // otherwise the frequency is 0 and the value is the inhomogeneous term.
  if (space_dim == 0) {
    if (is_empty()) {
      return false;
    }
    freq_n = 0;
    freq_d = 1;
    val_n = expr.inhomogeneous_term();
    val_d = 1;
    return true;
  }

  strong_closure_assign();
  // For an empty Octagonal shape, we simply return false.
  if (marked_empty()) {
    return false;
  }

  // The Octagonal shape has at least 1 dimension and is not empty.
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  PPL_DIRTY_TEMP_COEFFICIENT(coeff_j);
  PPL_DIRTY_TEMP_COEFFICIENT(numer);
  PPL_DIRTY_TEMP_COEFFICIENT(denom);
  Linear_Expression le = expr;
  // Boolean to keep track of a variable `v' in expression `le'.
  // If we can replace `v' by an expression using variables other
  // than `v' and are already in `le', then this is set to true.
  bool constant_v = false;

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const row_iterator m_end = matrix.row_end();

  PPL_DIRTY_TEMP_COEFFICIENT(val_denom);
  val_denom = 1;

  for (auto i_iter = m_begin; i_iter != m_end; i_iter += 2) {
    constant_v = false;
    dimension_type i = i_iter.index();
    const Variable v(i/2);
    coeff = le.coefficient(v);
    if (coeff == 0) {
      constant_v = true;
      continue;
    }
    // We check the unary constraints.
    row_reference m_i = *i_iter;
    row_reference m_ii = *(i_iter + 1);
    const N& m_i_ii = m_i[i + 1];
    const N& m_ii_i = m_ii[i];
    if ((!is_plus_infinity(m_i_ii) && !is_plus_infinity(m_ii_i))
        && (is_additive_inverse(m_i_ii, m_ii_i))) {
      // If `v' is constant, replace it in `le' by the value.
      numer_denom(m_i_ii, numer, denom);
      denom *= 2;
      le -= coeff*v;
      le *= denom;
      le -= numer*coeff;
      val_denom *= denom;
      constant_v = true;
      continue;
    }
    // Check the octagonal constraints between `v' and the other dimensions
    // that have non-zero coefficient in `le'.
    else {
      PPL_ASSERT(!constant_v);
      using namespace Implementation::Octagonal_Shapes;
      const dimension_type ci = coherent_index(i);
      for (auto j_iter = i_iter; j_iter != m_end; j_iter += 2) {
        dimension_type j = j_iter.index();
        const Variable vj(j/2);
        coeff_j = le.coefficient(vj);
        if (coeff_j == 0) {
          // The coefficient in `le' is 0, so do nothing.
          continue;
        }
        const dimension_type cj = coherent_index(j);
        const dimension_type cjj = coherent_index(j + 1);

        row_reference m_j = *(m_begin + j);
        row_reference m_cj = *(m_begin + cj);
        const N& m_j_i = m_j[i];
        const N& m_i_j = m_cj[ci];
        if ((!is_plus_infinity(m_i_j) && !is_plus_infinity(m_j_i))
            && (is_additive_inverse(m_i_j, m_j_i))) {
          // The coefficient for `vj' in `le' is not 0
          // and the constraint with `v' is an equality.
          // So apply this equality to eliminate `v' in `le'.
          numer_denom(m_i_j, numer, denom);
          le -= coeff*v;
          le += coeff*vj;
          le *= denom;
          le -= numer*coeff;
          val_denom *= denom;
          constant_v = true;
          break;
        }

        m_j = *(m_begin + (j + 1));
        m_cj = *(m_begin + cjj);
        const N& m_j_i1 = m_j[i];
        const N& m_i_j1 = m_cj[ci];
        if ((!is_plus_infinity(m_i_j1) && !is_plus_infinity(m_j_i1))
            && (is_additive_inverse(m_i_j1, m_j_i1))) {
          // The coefficient for `vj' in `le' is not 0
          // and the constraint with `v' is an equality.
          // So apply this equality to eliminate `v' in `le'.
          numer_denom(m_i_j1, numer, denom);
          le -= coeff*v;
          le -= coeff*vj;
          le *= denom;
          le -= numer*coeff;
          val_denom *= denom;
          constant_v = true;
          break;
        }
      }
      if (!constant_v) {
        // The expression `expr' is not constant.
        return false;
      }
    }
  }
  if (!constant_v) {
    // The expression `expr' is not constant.
    return false;
  }

  // The expression 'expr' is constant.
  freq_n = 0;
  freq_d = 1;

  // Reduce `val_n' and `val_d'.
  normalize2(le.inhomogeneous_term(), val_denom, val_n, val_d);
  return true;
}

/*!
    @satisfies PPL-SPEC-001155
*/
template <typename T>
bool
Octagonal_Shape<T>::constrains(const Variable var) const {
  // `var' should be one of the dimensions of the octagonal shape.
  const dimension_type var_space_dim = var.space_dimension();
  if (space_dimension() < var_space_dim) {
    throw_dimension_incompatible("constrains(v)", "v", var);
  }

  // An octagon known to be empty constrains all variables.
  // (Note: do not force emptiness check _yet_)
  if (marked_empty()) {
    return true;
  }

  // Check whether `var' is syntactically constrained.
  const dimension_type n_v = 2*(var_space_dim - 1);
  typename OR_Matrix<N>::const_row_iterator m_iter = matrix.row_begin() + n_v;
  typename OR_Matrix<N>::const_row_reference_type r_v = *m_iter;
  typename OR_Matrix<N>::const_row_reference_type r_cv = *(++m_iter);
  for (dimension_type h = m_iter.row_size(); h-- > 0; ) {
    if (!is_plus_infinity(r_v[h]) || !is_plus_infinity(r_cv[h])) {
      return true;
    }
  }
  ++m_iter;
  for (auto m_end = matrix.row_end();
       m_iter != m_end; ++m_iter) {
    typename OR_Matrix<N>::const_row_reference_type r = *m_iter;
    if (!is_plus_infinity(r[n_v]) || !is_plus_infinity(r[n_v + 1])) {
      return true;
    }
  }

  // `var' is not syntactically constrained:
  // now force an emptiness check.
  return is_empty();
}

template <typename T>
bool
Octagonal_Shape<T>::is_strong_coherent() const {
  // This method is only used by method OK() so as to check if a
  // strongly closed matrix is also strong-coherent, as it must be.
  const dimension_type num_rows = matrix.num_rows();

  // Allocated here once and for all.
  PPL_DIRTY_TEMP(N, semi_sum);
  // The strong-coherence is: for every indexes i and j (and i != j)
  // matrix[i][j] <= (matrix[i][ci] + matrix[cj][j])/2
  // where ci = i + 1, if i is even number or
  //       ci = i - 1, if i is odd.
  // Ditto for cj.
  for (dimension_type i = num_rows; i-- > 0; ) {
    typename OR_Matrix<N>::const_row_iterator iter = matrix.row_begin() + i;
    typename OR_Matrix<N>::const_row_reference_type m_i = *iter;
    using namespace Implementation::Octagonal_Shapes;
    const N& m_i_ci = m_i[coherent_index(i)];
    for (dimension_type j = matrix.row_size(i); j-- > 0; ) {
      // Note: on the main diagonal only PLUS_INFINITY can occur.
      if (i != j) {
        const auto m_cj = matrix[coherent_index(j)];
        const N& m_cj_j = m_cj[j];
        if (!is_plus_infinity(m_i_ci)
            && !is_plus_infinity(m_cj_j)) {
          // Compute (m_i_ci + m_cj_j)/2 into `semi_sum',
          // rounding the result towards plus infinity.
          if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                        && std::numeric_limits<coefficient_type_base>::is_bounded) {
            finite_upward_average_assign(semi_sum, m_i_ci, m_cj_j);
          }
          else {
            add_assign_r(semi_sum, m_i_ci, m_cj_j, ROUND_UP);
            div_2exp_assign_r(semi_sum, semi_sum, 1, ROUND_UP);
          }
          if (m_i[j] > semi_sum) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename T>
bool
Octagonal_Shape<T>::is_strongly_reduced() const {
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded
                || std::numeric_limits<coefficient_type_base>::is_integer) {
    if (marked_empty()) {
      return true;
    }
    std::vector<Bit_Row> retained(matrix.num_rows());
    for (dimension_type i = 0; i < matrix.num_rows(); ++i) {
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        if (i != j && !is_plus_infinity(matrix[i][j])) {
          retained[i].set(j);
        }
      }
    }
    return is_rounded_reduction_valid(retained);
  }
  // This method is only used in assertions: efficiency is not a must.

  // An empty octagon is already transitively reduced.
  if (marked_empty()) {
    return true;
  }

  Octagonal_Shape x = *this;
  // The matrix representing an OS is strongly reduced if, by removing
  // any constraint, the resulting matrix describes a different OS.
  for (auto iter = matrix.row_begin(),
         matrix_row_end = matrix.row_end(); iter != matrix_row_end; ++iter) {
    typename OR_Matrix<N>::const_row_reference_type m_i = *iter;
    const dimension_type i = iter.index();
    for (dimension_type j = iter.row_size(); j-- > 0; ) {
      if (!is_plus_infinity(m_i[j])) {
        Octagonal_Shape x_copy = *this;
        assign_r(x_copy.matrix[i][j], PLUS_INFINITY, ROUND_NOT_NEEDED);
        if (x == x_copy) {
          return false;
        }
      }
    }
  }
  // The octagon is just reduced.
  return true;
}

/*! Decides directional boundedness of an affine objective.
    @satisfies PPL-SPEC-001160
*/
template <typename T>
bool
Octagonal_Shape<T>::bounds(const Linear_Expression& expr,
                           const bool from_above) const {
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible((from_above
                                  ? "bounds_from_above(e)"
                                  : "bounds_from_below(e)"), "e", expr);
  }
  strong_closure_assign();

  // A zero-dimensional or empty octagon bounds everything.
  if ((space_dim == 0) || marked_empty()) {
    return true;
  }

  // The constraint `c' is used to check if `expr' is an octagonal difference
  // and, in this case, to select the cell.
  const Constraint& c = (from_above) ? (expr <= 0) : (expr >= 0);
  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  if (Octagonal_Shape_Helper
    ::extract_octagonal_difference(c, c.space_dimension(), num_vars,
                                   i, j, coeff)) {
    if (num_vars == 0) {
      return true;
    }
    // Select the cell to be checked.
    typename OR_Matrix<N>::const_row_iterator i_iter = matrix.row_begin() + i;
    typename OR_Matrix<N>::const_row_reference_type m_i = *i_iter;
    if constexpr (std::numeric_limits<coefficient_type_base>::is_exact
                  && !std::numeric_limits<coefficient_type_base>::is_bounded) {
      return !is_plus_infinity(m_i[j]);
    }
    else {
      if (!is_plus_infinity(m_i[j])) {
        return true;
      }
      using namespace Implementation::Shape_Congruence_Queries;
      const dimension_type size = 2*space_dim;
      const auto get_bound = [&](dimension_type row,
                                 dimension_type column) -> const N& {
        return matrix_at(row, column);
      };
      std::vector<bool> reached;
      std::vector<dimension_type> pending;
      if (finite_reachability(size, get_bound, i, j, reached, pending)) {
        return true;
      }
      // The failed first traversal left all its reachable flags available.
      const bool unary_path = reached[i ^ 1];
      // Strong closure has already certified nonemptiness, including the
      // exact feasibility repair for rounded or bounded native profiles.
      return unary_path
        && finite_reachability(size, get_bound, j ^ 1, j, reached, pending);
    }
  }
  else {
    // `c' is not an octagonal constraint: use the MIP solver.
    Optimization_Mode mode_bounds =
      from_above ? MAXIMIZATION : MINIMIZATION;
    MIP_Problem mip(space_dim, constraints(), expr, mode_bounds);
    return mip.solve() == OPTIMIZED_MIP_PROBLEM;
  }
}

/*! Computes the declared exact or outward bound without a witness.
    @satisfies PPL-SPEC-001160
*/
template <typename T>
bool
Octagonal_Shape<T>::max_min(const Linear_Expression& expr,
                            const bool maximize,
                            Coefficient& ext_n, Coefficient& ext_d,
                            bool& included) const {
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible((maximize
                                  ? "maximize(e, ...)"
                                  : "minimize(e, ...)"), "e", expr);
  }
  // Deal with zero-dim octagons first.
  if (space_dim == 0) {
    if (marked_empty()) {
      return false;
    }
    else {
      ext_n = expr.inhomogeneous_term();
      ext_d = 1;
      included = true;
      return true;
    }
  }

  strong_closure_assign();
  // For an empty OS we simply return false.
  if (marked_empty()) {
    return false;
  }

  // The constraint `c' is used to check if `expr' is an octagonal difference
  // and, in this case, to select the cell.
  const Constraint& c = (maximize) ? (expr <= 0) : (expr >= 0);
  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  // The scaled constant is not needed (and its double may not fit).
  if (!Octagonal_Shape_Helper
    ::extract_octagonal_difference(c, c.space_dimension(), num_vars,
                                   i, j, coeff)) {
    // `c' is not an octagonal constraint: use the MIP solver.
    Optimization_Mode max_min = (maximize) ? MAXIMIZATION : MINIMIZATION;
    MIP_Problem mip(space_dim, constraints(), expr, max_min);
    if (mip.solve() == OPTIMIZED_MIP_PROBLEM) {
      mip.optimal_value(ext_n, ext_d);
      included = true;
      return true;
    }
    else {
      // Here`expr' is unbounded in `*this'.
      return false;
    }
  }
  else {
    // `c' is an octagonal constraint.
    if (num_vars == 0) {
      ext_n = expr.inhomogeneous_term();
      ext_d = 1;
      included = true;
      return true;
    }

    // Select the cell to be checked.
    typename OR_Matrix<N>::const_row_iterator i_iter = matrix.row_begin() + i;
    typename OR_Matrix<N>::const_row_reference_type m_i = *i_iter;
    if (!is_plus_infinity(m_i[j])) {
      if (!std::numeric_limits<coefficient_type_base>::is_exact
          || std::numeric_limits<coefficient_type_base>::is_bounded
          || (std::numeric_limits<coefficient_type_base>::is_integer
              && num_vars == 1)) {
        // Apply the objective exactly to the cached bound. Rounding a
        // positive coefficient upward is unsound when the bound is negative;
        // evaluation in a bounded coefficient type can also overflow.
        // Unary cells bound twice the variable: halve exactly, even when
        // an integral cell contains an odd bound. Evaluate in rationals:
        // neither the cell nor the intermediate products need fit in a
        // bounded Coefficient when the optimum does. As in numer_denom(),
        // storing an optimum that does not fit throws std::overflow_error.
        PPL_DIRTY_TEMP(mpq_class, value);
        PPL_DIRTY_TEMP(mpq_class, operand);
        assign_r(value, m_i[j], ROUND_NOT_NEEDED);
        if (num_vars == 1) {
          value /= 2;
        }
        assign_r(operand, expr.coefficient(Variable(i/2)), ROUND_NOT_NEEDED);
        value *= abs(operand);
        if (!maximize) {
          value = -value;
        }
        assign_r(operand, expr.inhomogeneous_term(), ROUND_NOT_NEEDED);
        value += operand;
        ext_n = value.get_num();
        ext_d = value.get_den();
        included = true;
        return true;
      }
      PPL_DIRTY_TEMP(N, d);
      const Coefficient& b = expr.inhomogeneous_term();
      PPL_DIRTY_TEMP_COEFFICIENT(minus_b);
      neg_assign(minus_b, b);
      const Coefficient& sc_b = maximize ? b : minus_b;
      assign_r(d, sc_b, ROUND_UP);
      // Set `coeff_expr' to the absolute value of coefficient of a variable
      // of `expr'.
      PPL_DIRTY_TEMP(N, coeff_expr);
      const Coefficient& coeff_i = expr.coefficient(Variable(i/2));
      const int sign_i = sgn(coeff_i);
      if (sign_i > 0) {
        assign_r(coeff_expr, coeff_i, ROUND_UP);
      }
      else {
        PPL_DIRTY_TEMP_COEFFICIENT(minus_coeff_i);
        neg_assign(minus_coeff_i, coeff_i);
        assign_r(coeff_expr, minus_coeff_i, ROUND_UP);
      }
      // Approximating the maximum/minimum of `expr'.
      if (num_vars == 1) {
        PPL_DIRTY_TEMP(N, m_i_j);
        div_2exp_assign_r(m_i_j, m_i[j], 1, ROUND_UP);
        add_mul_assign_r(d, coeff_expr, m_i_j, ROUND_UP);
      }
      else {
        add_mul_assign_r(d, coeff_expr, m_i[j], ROUND_UP);
      }
      numer_denom(d, ext_n, ext_d);
      if (!maximize) {
        neg_assign(ext_n);
      }
      included = true;
      return true;
    }

    // The `expr' is unbounded.
    return false;
  }
}

/*! Computes an exact extremum and a member attaining it.
    @satisfies PPL-SPEC-001160
*/
template <typename T>
bool
Octagonal_Shape<T>::max_min(const Linear_Expression& expr,
                            const bool maximize,
                            Coefficient& ext_n, Coefficient& ext_d,
                            bool& included, Generator& g) const {
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible((maximize
                                  ? "maximize(e, ...)"
                                  : "minimize(e, ...)"), "e", expr);
  }
  // Deal with zero-dim octagons first.
  if (space_dim == 0) {
    if (marked_empty()) {
      return false;
    }
    else {
      ext_n = expr.inhomogeneous_term();
      ext_d = 1;
      included = true;
      g = point();
      return true;
    }
  }

  strong_closure_assign();
  // For an empty OS we simply return false.
  if (marked_empty()) {
    return false;
  }
  if (!is_universe()) {
    // We use MIP_Problems to handle constraints that are not
    // octagonal difference.
    Optimization_Mode max_min = (maximize) ? MAXIMIZATION : MINIMIZATION;
    MIP_Problem mip(space_dim, constraints(), expr, max_min);
    if (mip.solve() == OPTIMIZED_MIP_PROBLEM) {
      g = mip.optimizing_point();
      mip.evaluate_objective_function(g, ext_n, ext_d);
      included = true;
      return true;
    }
  }
  else if (expr.all_homogeneous_terms_are_zero()) {
    // A constant objective is attained at the origin of the universe.
    ext_n = expr.inhomogeneous_term();
    ext_d = 1;
    included = true;
    g = point();
    g.set_space_dimension(space_dim);
    return true;
  }
  else {
    // A nonconstant objective is unbounded over the universe; use the failure return below.
  }
  // The `expr' is unbounded.
  return false;
}

/*!
    @satisfies PPL-SPEC-001158
*/
template <typename T>
Poly_Con_Relation
Octagonal_Shape<T>::relation_with(const Congruence& cg) const {
  dimension_type cg_space_dim = cg.space_dimension();

  // Dimension-compatibility check.
  if (cg_space_dim > space_dim) {
    throw_dimension_incompatible("relation_with(cg)", cg);
  }

  // If the congruence is an equality,
  // find the relation with the equivalent equality constraint.
  if (cg.is_equality()) {
    Constraint c(cg);
    return relation_with(c);
  }

  strong_closure_assign();

  if (marked_empty()) {
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }

  if (space_dim == 0) {
    if (cg.is_inconsistent()) {
      return Poly_Con_Relation::is_disjoint();
    }
    else {
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included();
    }
  }

  if (!std::numeric_limits<coefficient_type_base>::is_exact
      || std::numeric_limits<coefficient_type_base>::is_bounded
      || std::numeric_limits<coefficient_type_base>::is_integer) {
    using namespace Implementation::Shape_Congruence_Queries;
    Linear_Expression le(cg.expression());
    const Coefficient& modulus = cg.modulus();
    dimension_type axis = 0;
    for (; axis < le.space_dimension(); ++axis) {
      if (le.coefficient(Variable(axis)) != 0) {
        break;
      }
    }
    const bool try_axis = (axis < le.space_dimension())
      && (le.inhomogeneous_term() % modulus == 0);
    bool origin = false;
    bool positive = true;
    bool negative = true;
    if (try_axis) {
      origin = true;
      for (dimension_type i = 0; (i < (2*space_dim)) && origin; ++i) {
        const auto row = matrix[i];
        for (dimension_type j = 0, end = matrix.row_size(i); j < end; ++j) {
          const int sign = sgn(row[j]);
          if (sign < 0) {
            origin = false;
            break;
          }
          if ((sign == 0) && try_axis) {
            const int di = ((i/2) == axis) ? (((i%2) == 0) ? 1 : -1) : 0;
            const int dj = ((j/2) == axis) ? (((j%2) == 0) ? 1 : -1) : 0;
            if (dj > di) {
              positive = false;
            }
            if (dj < di) {
              negative = false;
            }
          }
        }
      }
    }
    // Stored coherent counterparts have the same directional derivative.
    // Positive bounds admit a small axis step; zero bounds forbid exactly
    // those signs whose derivative is positive. No point is rounded here.
    if (origin && try_axis && (positive || negative)) {
      return Poly_Con_Relation::strictly_intersects();
    }

    const Constraint c(le <= 0);
    dimension_type num_vars = 0;
    dimension_type i = 0;
    dimension_type j = 0;
    PPL_DIRTY_TEMP_COEFFICIENT(coeff);
    if (!Octagonal_Shape_Helper
        ::extract_octagonal_difference(c, c.space_dimension(), num_vars,
                                      i, j, coeff)) {
      return mip_relation(*this, le, modulus);
    }
    const auto get_bound = [&](dimension_type row,
                               dimension_type column) -> const N& {
      return matrix_at(row, column);
    };
    bool bounded = false;
    Poly_Con_Relation relation = Poly_Con_Relation::strictly_intersects();
    if (num_vars == 0) {
      relation = constant_relation(le.inhomogeneous_term(), modulus);
    }
    else {
      PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
      PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
      PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
      PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
      bool included;
      if (minimize(le, min_numer, min_denom, included)
          && maximize(le, max_numer, max_denom, included)) {
        bounded = true;
        relation = bounded_relation(min_numer, min_denom, max_numer, max_denom,
                                     modulus);
      }
    }
    // Closure certifies nonemptiness even when its bounds are rounded.
    // An outer interval decides disjointness or a single congruent value;
    // strict intersection still requires attainable endpoints.
    if (relation != Poly_Con_Relation::strictly_intersects()) {
      return Poly_Con_Relation(relation);
    }
    if (bounded && cached_bounds_attained<true, N>(2*space_dim, get_bound, i, j)) {
      return Poly_Con_Relation(relation);
    }
    PPL_DIRTY_TEMP_COEFFICIENT(magnitude);
    magnitude = (num_vars == 0) ? Coefficient_one()
      : le.coefficient(Variable(i/2));
    if (magnitude < 0) {
      neg_assign(magnitude);
    }
    return graph_relation<true>(2*space_dim, get_bound, num_vars, i, j,
                                 magnitude, le.inhomogeneous_term(), modulus);
  }

  using namespace Implementation::Shape_Congruence_Queries;
  Linear_Expression le(cg.expression());
  const Coefficient& modulus = cg.modulus();
  const Constraint c(le <= 0);
  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  if (!Octagonal_Shape_Helper
      ::extract_octagonal_difference(c, c.space_dimension(), num_vars,
                                    i, j, coeff)) {
    return mip_relation(*this, le, modulus);
  }
  if (num_vars == 0) {
    return constant_relation(le.inhomogeneous_term(), modulus);
  }
  // Name the row proxies: binding a reference to an element reached
  // through a temporary proxy triggers GCC's -Wdangling-reference.
  typename OR_Matrix<N>::const_row_reference_type neg_lower_row = matrix[i ^ 1];
  typename OR_Matrix<N>::const_row_reference_type upper_row = matrix[i];
  const N& neg_lower = neg_lower_row[j ^ 1];
  const N& upper = upper_row[j];
  if (is_plus_infinity(neg_lower) || is_plus_infinity(upper)) {
    return Poly_Con_Relation::strictly_intersects();
  }
  PPL_DIRTY_TEMP_COEFFICIENT(magnitude);
  magnitude = le.coefficient(Variable(i/2));
  if (magnitude < 0) {
    neg_assign(magnitude);
  }
  if (num_vars == 1) {
    return native_interval_relation<true>(le, magnitude, neg_lower, upper, modulus);
  }
  return native_interval_relation<false>(le, magnitude, neg_lower, upper, modulus);
}

/*!
    @satisfies PPL-SPEC-001157
*/
template <typename T>
Poly_Con_Relation
Octagonal_Shape<T>::relation_with(const Constraint& c) const {
  dimension_type c_space_dim = c.space_dimension();

  // Dimension-compatibility check.
  if (c_space_dim > space_dim) {
    throw_dimension_incompatible("relation_with(c)", c);
  }

  // The closure needs to make explicit the implicit constraints.
  strong_closure_assign();

  if (marked_empty()) {
    return Poly_Con_Relation::saturates()
      && Poly_Con_Relation::is_included()
      && Poly_Con_Relation::is_disjoint();
  }

  if (space_dim == 0) {
    // Trivially false zero-dimensional constraint.
    if ((c.is_equality() && (c.inhomogeneous_term() != 0))
        || (c.is_inequality() && (c.inhomogeneous_term() < 0))) {
      return Poly_Con_Relation::is_disjoint();
    }
    else if (c.is_strict_inequality() && (c.inhomogeneous_term() == 0)) {
      // The constraint 0 > 0 implicitly defines the hyperplane 0 = 0;
      // thus, the zero-dimensional point also saturates it.
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_disjoint();
    }

    // Trivially true zero-dimensional constraint.
    else if (c.is_equality() || (c.inhomogeneous_term() == 0)) {
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included();
    }
    else {
      // The zero-dimensional point saturates
      // neither the positivity constraint 1 >= 0,
      // nor the strict positivity constraint 1 > 0.
      return Poly_Con_Relation::is_included();
    }
  }

  dimension_type num_vars = 0;
  dimension_type i = 0;
  dimension_type j = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  if (!Octagonal_Shape_Helper
    ::extract_octagonal_difference(c, c_space_dim, num_vars,
                                   i, j, coeff)) {
    // Constraints that are not octagonal differences.
    // Use maximize() and minimize() to do much of the work.

    // Find the linear expression for the constraint and use that to
    // find if the expression is bounded from above or below and if it
    // is, find the maximum and minimum values.
    Linear_Expression le;
    le.set_space_dimension(c.space_dimension());
    le.linear_combine(c.expr, Coefficient_one(), Coefficient_one(),
                      1, c_space_dim + 1);

    PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
    PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
    bool max_included;
    PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
    PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
    bool min_included;
    bool bounded_above = maximize(le, max_numer, max_denom, max_included);
    bool bounded_below = minimize(le, min_numer, min_denom, min_included);
    if (!bounded_above) {
      if (!bounded_below) {
        return Poly_Con_Relation::strictly_intersects();
      }
      min_numer += c.inhomogeneous_term() * min_denom;
      switch (sgn(min_numer)) {
      default:
        // All possible sign results are handled by the case labels.
        break;
      case 1:
        if (c.is_equality()) {
          return Poly_Con_Relation::is_disjoint();
        }
        return Poly_Con_Relation::is_included();
      case 0:
        if (c.is_strict_inequality() || c.is_equality()) {
          return Poly_Con_Relation::strictly_intersects();
        }
        return Poly_Con_Relation::is_included();
      case -1:
        return Poly_Con_Relation::strictly_intersects();
      }
    }
    if (!bounded_below) {
      max_numer += c.inhomogeneous_term() * max_denom;
      switch (sgn(max_numer)) {
      default:
        // All possible sign results are handled by the case labels.
        break;
      case 1:
        return Poly_Con_Relation::strictly_intersects();
      case 0:
        if (c.is_strict_inequality()) {
          return Poly_Con_Relation::is_disjoint();
        }
        return Poly_Con_Relation::strictly_intersects();
      case -1:
        return Poly_Con_Relation::is_disjoint();
      }
    }
    else {
      max_numer += c.inhomogeneous_term() * max_denom;
      min_numer += c.inhomogeneous_term() * min_denom;
      switch (sgn(max_numer)) {
      default:
        // All possible sign results are handled by the case labels.
        break;
      case 1:
        switch (sgn(min_numer)) {
        default:
          // All possible sign results are handled by the case labels.
          break;
        case 1:
          if (c.is_equality()) {
            return Poly_Con_Relation::is_disjoint();
          }
          return Poly_Con_Relation::is_included();
        case 0:
          if (c.is_equality()) {
            return Poly_Con_Relation::strictly_intersects();
          }
          if (c.is_strict_inequality()) {
            return Poly_Con_Relation::strictly_intersects();
          }
          return Poly_Con_Relation::is_included();
        case -1:
          return Poly_Con_Relation::strictly_intersects();
        }
        PPL_UNREACHABLE;
      case 0:
        if (min_numer == 0) {
          if (c.is_strict_inequality()) {
            return Poly_Con_Relation::is_disjoint()
              && Poly_Con_Relation::saturates();
          }
          return Poly_Con_Relation::is_included()
            && Poly_Con_Relation::saturates();
        }
        if (c.is_strict_inequality()) {
          return Poly_Con_Relation::is_disjoint();
        }
        return Poly_Con_Relation::strictly_intersects();
      case -1:
        return Poly_Con_Relation::is_disjoint();
      }
    }
  }

  if (num_vars == 0) {
    // Dealing with a trivial constraint.
    switch (sgn(c.inhomogeneous_term())) {
    default:
      // All possible sign results are handled by the case labels.
      break;
    case -1:
      return Poly_Con_Relation::is_disjoint();
    case 0:
      if (c.is_strict_inequality()) {
        return Poly_Con_Relation::saturates()
          && Poly_Con_Relation::is_disjoint();
      }
      return Poly_Con_Relation::saturates()
        && Poly_Con_Relation::is_included();
    case 1:
      if (c.is_equality()) {
        return Poly_Con_Relation::is_disjoint();
      }
      return Poly_Con_Relation::is_included();
    }
  }

  // Select the cell to be checked for the "<=" part of constraint.
  typename OR_Matrix<N>::const_row_iterator i_iter = matrix.row_begin() + i;
  typename OR_Matrix<N>::const_row_reference_type m_i = *i_iter;
  const N& m_i_j = m_i[j];
  // Set `coeff' to the absolute value of itself.
  if (coeff < 0) {
    neg_assign(coeff);
  }

  // Select the cell to be checked for the ">=" part of constraint.
  // Select the right row of the cell.
  if ((i % 2) == 0) {
    ++i_iter;
  }
  else {
    --i_iter;
  }
  typename OR_Matrix<N>::const_row_reference_type m_ci = *i_iter;
  using namespace Implementation::Octagonal_Shapes;
  const N& m_ci_cj = m_ci[coherent_index(j)];
  // The following variables of mpq_class type are used to be precise
  // when the octagon is defined by integer constraints.
  PPL_DIRTY_TEMP(mpq_class, q_x);
  PPL_DIRTY_TEMP(mpq_class, q_y);
  PPL_DIRTY_TEMP(mpq_class, d);
  PPL_DIRTY_TEMP(mpq_class, d1);
  PPL_DIRTY_TEMP(mpq_class, c_denom);
  assign_r(c_denom, coeff, ROUND_NOT_NEEDED);
  assign_r(d, c.inhomogeneous_term(), ROUND_NOT_NEEDED);
  // Unary cells bound twice the variable. Scale the threshold directly
  // in rationals so a representable public constant may have a larger double.
  if (num_vars == 1) {
    d *= 2;
  }
  d /= c_denom;
  d1 = -d;

  if (is_plus_infinity(m_i_j)) {
    if (!is_plus_infinity(m_ci_cj)) {
      // `*this' is in the following form:
      // `-m_ci_cj <= v - u'.
      // In this case `*this' is disjoint from `c' if
      // `-m_ci_cj > d' (`-m_ci_cj >= d' if c is a strict inequality),
      // i.e., if `m_ci_cj < d1' (`m_ci_cj <= d1'
      // if c is a strict inequality).
      assign_r(q_y, m_ci_cj, ROUND_NOT_NEEDED);
      if (q_y < d1) {
        return Poly_Con_Relation::is_disjoint();
      }
      if ((q_y == d1) && c.is_strict_inequality()) {
        return Poly_Con_Relation::is_disjoint();
      }
    }

    // In all other cases `*this' intersects `c'.
    if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded
                  || std::numeric_limits<coefficient_type_base>::is_integer) {
      using namespace Implementation::Shape_Congruence_Queries;
      const auto get_bound = [&](dimension_type row,
                                 dimension_type column) -> const N& {
        return matrix_at(row, column);
      };
      // Extraction identifies the negative side of c's affine expression.
      // Reverse its nodes to recover the original expression's endpoints.
      if constexpr (std::numeric_limits<coefficient_type_base>::is_exact
                    && !std::numeric_limits<coefficient_type_base>::is_bounded) {
        // Doubled unary bounds are exact and unchanged by strengthening.
        if (num_vars == 1) {
          return Poly_Con_Relation::strictly_intersects();
        }
        return cached_integer_octagonal_constraint_relation(
          get_bound, i, j, d, false, !is_plus_infinity(m_ci_cj),
          q_x, q_y, d1, c_denom, c.is_equality(), c.is_strict_inequality());
      }
      else {
        const auto relate = [&](const mpq_class* lower, const mpq_class* upper) {
          return constraint_endpoint_relation(lower, upper, c.is_equality(),
                                                c.is_strict_inequality());
        };
        return graph_endpoint_relation<true>(2*space_dim, get_bound, num_vars,
                                               j, i, coeff,
                                               c.inhomogeneous_term(), relate,
                                               q_x, q_y, d, d1, c_denom);
      }
    }
    return Poly_Con_Relation::strictly_intersects();
  }

  // Here `m_i_j' is not plus-infinity.
  assign_r(q_x, m_i_j, ROUND_NOT_NEEDED);

  if (!is_plus_infinity(m_ci_cj)) {
    assign_r(q_y, m_ci_cj, ROUND_NOT_NEEDED);
    if ((q_x == d) && (q_y == d1)) {
      if (c.is_strict_inequality()) {
        return Poly_Con_Relation::saturates()
          && Poly_Con_Relation::is_disjoint();
      }
      else {
        return Poly_Con_Relation::saturates()
          && Poly_Con_Relation::is_included();
      }
    }
    // `*this' is disjoint from `c' when
    // `m_ci_cj < d1' (`m_ci_cj <= d1' if `c' is a strict inequality).
    if (q_y < d1) {
      return Poly_Con_Relation::is_disjoint();
    }
    if ((q_y == d1) && c.is_strict_inequality()) {
      return Poly_Con_Relation::is_disjoint();
    }
  }

  // Here `m_ci_cj' can be also plus-infinity.
  // If `c' is an equality, `*this' is disjoint from `c' if
  // `m_i_j < d'.
  if (d > q_x) {
    if (c.is_equality()) {
      return Poly_Con_Relation::is_disjoint();
    }
    else {
      return Poly_Con_Relation::is_included();
    }
  }

  if ((d == q_x) && c.is_nonstrict_inequality()) {
    return Poly_Con_Relation::is_included();
  }
  // In all other cases `*this' intersects `c'.
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded
                  || std::numeric_limits<coefficient_type_base>::is_integer) {
      using namespace Implementation::Shape_Congruence_Queries;
      const auto get_bound = [&](dimension_type row,
                                 dimension_type column) -> const N& {
        return matrix_at(row, column);
      };
      // Extraction identifies the negative side of c's affine expression.
      // Reverse its nodes to recover the original expression's endpoints.
      if constexpr (std::numeric_limits<coefficient_type_base>::is_exact
                    && !std::numeric_limits<coefficient_type_base>::is_bounded) {
        // Doubled unary bounds are exact and unchanged by strengthening.
        if (num_vars == 1) {
          return Poly_Con_Relation::strictly_intersects();
        }
        return cached_integer_octagonal_constraint_relation(
          get_bound, i, j, d, true, !is_plus_infinity(m_ci_cj),
          q_x, q_y, d1, c_denom, c.is_equality(), c.is_strict_inequality());
      }
      else {
        const auto relate = [&](const mpq_class* lower, const mpq_class* upper) {
          return constraint_endpoint_relation(lower, upper, c.is_equality(),
                                                c.is_strict_inequality());
        };
        return graph_endpoint_relation<true>(2*space_dim, get_bound, num_vars,
                                               j, i, coeff,
                                               c.inhomogeneous_term(), relate,
                                               q_x, q_y, d, d1, c_denom);
      }
    }
    return Poly_Con_Relation::strictly_intersects();
}

/*!
    @satisfies PPL-SPEC-001159
*/
template <typename T>
Poly_Gen_Relation
Octagonal_Shape<T>::relation_with(const Generator& g) const {
  const dimension_type g_space_dim = g.space_dimension();

  // Dimension-compatibility check.
  if (space_dim < g_space_dim) {
    throw_dimension_incompatible("relation_with(g)", g);
  }

  // The closure needs to make explicit the implicit constraints and if the
  // octagon is empty.
  strong_closure_assign();

  // The empty octagon cannot subsume a generator.
  if (marked_empty()) {
    return Poly_Gen_Relation::nothing();
  }

  // A universe octagon in a zero-dimensional space subsumes
  // all the generators of a zero-dimensional space.
  if (space_dim == 0) {
    return Poly_Gen_Relation::subsumes();
  }

  const bool is_line = g.is_line();
  const bool is_line_or_ray = g.is_line_or_ray();

  // The relation between the octagon and the given generator is obtained
  // checking if the generator satisfies all the constraints in the octagon.
  // To check if the generator satisfies all the constraints it's enough
  // studying the sign of the scalar product between the generator and
  // all the constraints in the octagon.

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const row_iterator m_end = matrix.row_end();

  PPL_DIRTY_TEMP_COEFFICIENT(numer);
  PPL_DIRTY_TEMP_COEFFICIENT(denom);
  PPL_DIRTY_TEMP_COEFFICIENT(product);

  // We find in `*this' all the constraints.
  for (auto i_iter = m_begin; i_iter != m_end; i_iter += 2) {
    dimension_type i = i_iter.index();
    row_reference m_i = *i_iter;
    row_reference m_ii = *(i_iter + 1);
    const N& m_i_ii = m_i[i + 1];
    const N& m_ii_i = m_ii[i];
    // We have the unary constraints.
    const Variable x(i/2);
    const Coefficient& g_coeff_x
      = (x.space_dimension() > g_space_dim)
      ? Coefficient_zero()
      : g.coefficient(x);
    if (is_additive_inverse(m_i_ii, m_ii_i)) {
      // The constraint has form ax = b.
      // To satisfy the constraint it is necessary that the scalar product
      // is not zero. The scalar product has the form
      // 'denom * g_coeff_x - numer * g.divisor()'.
      numer_denom(m_ii_i, numer, denom);
      denom *= 2;
      product = denom * g_coeff_x;
      // Note that if the generator `g' is a line or a ray,
      // its divisor is zero.
      if (!is_line_or_ray) {
        neg_assign(numer);
        add_mul_assign(product, numer, g.divisor());
      }
      if (product != 0) {
        return Poly_Gen_Relation::nothing();
      }
    }
    // We have 0, 1 or 2 inequality constraints.
    else {
      if (!is_plus_infinity(m_i_ii)) {
        // The constraint has form -ax <= b.
        // If the generator is a line it's necessary to check if
        // the scalar product is not zero, if it is positive otherwise.
        numer_denom(m_i_ii, numer, denom);
        denom *= -2;
        product = denom * g_coeff_x;
        // Note that if the generator `g' is a line or a ray,
        // its divisor is zero.
        if (!is_line_or_ray) {
          neg_assign(numer);
          add_mul_assign(product, numer, g.divisor());
        }
        if (is_line && (product != 0)) {
          return Poly_Gen_Relation::nothing();
        }
        else
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive and the scalar
          // product has the form
          // '-denom * g.coeff_x - numer * g.divisor()'.
          if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
          else {
            // This generator satisfies the bound; continue checking the remaining constraints.
          }
      }
      if (!is_plus_infinity(m_ii_i)) {
        // The constraint has form ax <= b.
        numer_denom(m_ii_i, numer, denom);
        denom *= 2;
        product = denom * g_coeff_x;
         // Note that if the generator `g' is a line or a ray,
        // its divisor is zero.
        if (!is_line_or_ray) {
          neg_assign(numer);
          add_mul_assign(product, numer , g.divisor());
        }
        if (is_line && (product != 0)) {
          return Poly_Gen_Relation::nothing();
        }
        else {
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive and the scalar
          // product has the form
          // 'denom * g_coeff_x - numer * g.divisor()'.
          if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
        }
      }
    }
  }

  // We have the binary constraints.
  for (auto i_iter = m_begin ; i_iter != m_end; i_iter += 2) {
    dimension_type i = i_iter.index();
    row_reference m_i = *i_iter;
    row_reference m_ii = *(i_iter + 1);
    for (dimension_type j = 0; j < i; j += 2) {
      const N& m_i_j = m_i[j];
      const N& m_ii_jj = m_ii[j + 1];
      const N& m_ii_j = m_ii[j];
      const N& m_i_jj = m_i[j + 1];
      const Variable x(j/2);
      const Variable y(i/2);
      const Coefficient& g_coeff_x
        = (x.space_dimension() > g_space_dim)
        ? Coefficient_zero()
        : g.coefficient(x);
      const Coefficient& g_coeff_y
        = (y.space_dimension() > g_space_dim)
        ? Coefficient_zero()
        : g.coefficient(y);

      const bool difference_is_equality = is_additive_inverse(m_ii_jj, m_i_j);
      if (difference_is_equality) {
        // The constraint has form a*x - a*y = b.
        // The scalar product has the form
        // 'denom * coeff_x - denom * coeff_y - numer * g.divisor()'.
        // To satisfy the constraint it's necessary that the scalar product
        // is not zero.
        numer_denom(m_i_j, numer, denom);
        product = denom * g_coeff_x;
        neg_assign(denom);
        add_mul_assign(product, denom, g_coeff_y);
        // Note that if the generator `g' is a line or a ray,
        // its divisor is zero.
        if (!is_line_or_ray) {
          neg_assign(numer);
          add_mul_assign(product, numer, g.divisor());
        }
        if (product != 0) {
          return Poly_Gen_Relation::nothing();
        }
      }
      else {
        if (!is_plus_infinity(m_i_j)) {
          // The constraint has form a*x - a*y <= b.
          // The scalar product has the form
          // 'denom * coeff_x - denom * coeff_y - numer * g.divisor()'.
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive.
          numer_denom(m_i_j, numer, denom);
          product = denom * g_coeff_x;
          neg_assign(denom);
          add_mul_assign(product, denom, g_coeff_y);
          // Note that if the generator `g' is a line or a ray,
          // its divisor is zero.
          if (!is_line_or_ray) {
            neg_assign(numer);
            add_mul_assign(product, numer, g.divisor());
          }
          if (is_line && (product != 0)) {
            return Poly_Gen_Relation::nothing();
          }
          else if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
          else {
            // This generator satisfies the difference bound; continue checking the remaining
            // constraints.
          }
        }
        if (!is_plus_infinity(m_ii_jj)) {
          // The constraint has form -a*x + a*y <= b.
          // The scalar product has the form
          // '-denom * coeff_x + denom * coeff_y - numer * g.divisor()'.
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive.
          numer_denom(m_ii_jj, numer, denom);
          product = denom * g_coeff_y;
          neg_assign(denom);
          add_mul_assign(product, denom, g_coeff_x);
          // Note that if the generator `g' is a line or a ray,
          // its divisor is zero.
          if (!is_line_or_ray) {
            neg_assign(numer);
            add_mul_assign(product, numer, g.divisor());
          }
          if (is_line && (product != 0)) {
            return Poly_Gen_Relation::nothing();
          }
          else if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
          else {
            // This generator satisfies the difference bound; continue checking the remaining
            // constraints.
          }
        }
      }

      const bool sum_is_equality = is_additive_inverse(m_i_jj, m_ii_j);
      if (sum_is_equality) {
        // The constraint has form a*x + a*y = b.
        // The scalar product has the form
        // 'denom * coeff_x + denom * coeff_y - numer * g.divisor()'.
        // To satisfy the constraint it's necessary that the scalar product
        // is not zero.
        numer_denom(m_ii_j, numer, denom);
        product = denom * g_coeff_x;
        add_mul_assign(product, denom, g_coeff_y);
        // Note that if the generator `g' is a line or a ray,
        // its divisor is zero.
        if (!is_line_or_ray) {
          neg_assign(numer);
          add_mul_assign(product, numer, g.divisor());
        }
        if (product != 0) {
          return Poly_Gen_Relation::nothing();
        }
      }
      else {
        if (!is_plus_infinity(m_i_jj)) {
          // The constraint has form -a*x - a*y <= b.
          // The scalar product has the form
          // '-denom * coeff_x - denom * coeff_y - numer * g.divisor()'.
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive.
          numer_denom(m_i_jj, numer, denom);
          neg_assign(denom);
          product = denom * g_coeff_x;
          add_mul_assign(product, denom, g_coeff_y);
          // Note that if the generator `g' is a line or a ray,
          // its divisor is zero.
          if (!is_line_or_ray) {
            neg_assign(numer);
            add_mul_assign(product, numer, g.divisor());
          }
          if (is_line && (product != 0)) {
            return Poly_Gen_Relation::nothing();
          }
          else if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
          else {
            // This generator satisfies the sum bound; continue checking the remaining
            // constraints.
          }
        }
        if (!is_plus_infinity(m_ii_j)) {
          // The constraint has form a*x + a*y <= b.
          // The scalar product has the form
          // 'denom * coeff_x + denom * coeff_y - numer * g.divisor()'.
          // If the generator is not a line it's necessary to check
          // that the scalar product sign is not positive.
          numer_denom(m_ii_j, numer, denom);
          product = denom * g_coeff_x;
          add_mul_assign(product, denom, g_coeff_y);
          // Note that if the generator `g' is a line or a ray,
          // its divisor is zero.
          if (!is_line_or_ray) {
            neg_assign(numer);
            add_mul_assign(product, numer, g.divisor());
          }
          if (is_line && (product != 0)) {
            return Poly_Gen_Relation::nothing();
          }
          else if (product > 0) {
            return Poly_Gen_Relation::nothing();
          }
          else {
            // This generator satisfies the sum bound; continue checking the remaining
            // constraints.
          }
        }
      }
    }
  }
  // If this point is reached the constraint 'g' satisfies
  // all the constraints in the octagon.
  return Poly_Gen_Relation::subsumes();
}

/*! Derives outward coherent closure bounds while preserving the real set.
    @satisfies PPL-SPEC-001146
*/
template <typename T>
void
Octagonal_Shape<T>::strong_closure_assign() const {
  // Do something only if necessary (zero-dim implies strong closure).
  if (marked_empty() || marked_strongly_closed() || (space_dim == 0)) {
    return;
  }
  // Even though the octagon will not change, its internal representation
  // is going to be modified by the closure algorithm.
  Octagonal_Shape& x = const_cast<Octagonal_Shape<T>&>(*this);

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;

  const dimension_type n_rows = x.matrix.num_rows();
  const row_iterator m_begin = x.matrix.row_begin();
  const row_iterator m_end = x.matrix.row_end();

  // This algorithm is given by two steps: the first one is a simple
  // adaptation of the `shortest-path closure' using the Floyd-Warshall
  // algorithm; the second one is the `strong-coherence' algorithm.
  // It is important to note that after the strong-coherence,
  // the octagon is still shortest-path closed and hence, strongly closed.

  // Recall that, given an index `h', we indicate with `ch' the coherent
  // index, i.e., the index such that:
  //   ch = h + 1, if h is an even number;
  //   ch = h - 1, if h is an odd number.

  typename OR_Matrix<N>::element_iterator iter_ij;
  std::vector<N> vec_k(n_rows);
  std::vector<N> vec_ck(n_rows);
  PPL_DIRTY_TEMP(N, sum1);
  PPL_DIRTY_TEMP(N, sum2);
  row_reference x_k;
  row_reference x_ck;
  row_reference x_i;
  row_reference x_ci;

  // Acquire the temporary storage before changing the diagonal: an
  // allocation failure must leave the octagon ready for another closure.
  for (auto i = m_begin; i != m_end; ++i) {
    PPL_ASSERT(is_plus_infinity((*i)[i.index()]));
    assign_r((*i)[i.index()], 0, ROUND_NOT_NEEDED);
  }

  // Since the index `j' of the inner loop will go from 0 up to `i',
  // the three nested loops have to be executed twice.
  for (int twice = 0; twice < 2; ++twice) {

    row_iterator x_k_iter = m_begin;
    row_iterator x_i_iter = m_begin;
    for (dimension_type k = 0; k < n_rows; k += 2) {
      const dimension_type ck = k + 1;
      // Re-initialize the element iterator.
      iter_ij = x.matrix.element_begin();
      // Compute the row references `x_k' and `x_ck'.
      x_k  = *x_k_iter;
      ++x_k_iter;
      x_ck = *x_k_iter;
      ++x_k_iter;

      for (dimension_type i = 0; i <= k; i += 2) {
        const dimension_type ci = i + 1;
        // Storing x_k_i == x_ci_ck.
        vec_k[i] = x_k[i];
        // Storing x_k_ci == x_i_ck.
        vec_k[ci] = x_k[ci];
        // Storing x_ck_i == x_ci_k.
        vec_ck[i] = x_ck[i];
        // Storing x_ck_ci == x_i_k.
        vec_ck[ci] = x_ck[ci];
      }
      x_i_iter = x_k_iter;
      for (dimension_type i = k + 2; i < n_rows; i += 2) {
        const dimension_type ci = i + 1;
        x_i = *x_i_iter;
        ++x_i_iter;
        x_ci = *x_i_iter;
        ++x_i_iter;
        // Storing x_k_i == x_ci_ck.
        vec_k[i] = x_ci[ck];
        // Storing x_k_ci == x_i_ck.
        vec_k[ci] = x_i[ck];
        // Storing x_ck_i == x_ci_k.
        vec_ck[i] = x_ci[k];
        // Storing x_ck_ci == x_i_k.
        vec_ck[ci] = x_i[k];
      }

      for (dimension_type i = 0; i < n_rows; ++i) {
        using namespace Implementation::Octagonal_Shapes;
        const dimension_type ci = coherent_index(i);
        const N& vec_k_ci = vec_k[ci];
        const N& vec_ck_ci = vec_ck[ci];
        // Unfolding two iterations on `j': this ensures that
        // the loop exit condition `j <= i' is OK.
        for (dimension_type j = 0; j <= i; ) {
          // First iteration: compute
          //
          // <CODE>
          //   sum1 = x_i_k + x_k_j == x_ck_ci + x_k_j;
          //   sum2 = x_i_ck + x_ck_j == x_k_ci + x_ck_j;
          // </CODE>
          add_assign_r(sum1, vec_ck_ci, vec_k[j], ROUND_UP);
          add_assign_r(sum2, vec_k_ci, vec_ck[j], ROUND_UP);
          min_assign(sum1, sum2);
          min_assign(*iter_ij, sum1);
          // Exiting the first iteration: loop index control.
          ++j;
          ++iter_ij;
          // Second iteration: ditto.
          add_assign_r(sum1, vec_ck_ci, vec_k[j], ROUND_UP);
          add_assign_r(sum2, vec_k_ci, vec_ck[j], ROUND_UP);
          min_assign(sum1, sum2);
          min_assign(*iter_ij, sum1);
          // Exiting the second iteration: loop index control.
          ++j;
          ++iter_ij;
        }
      }
    }
  }

  // A negative diagonal entry proves emptiness. Rounded or saturated
  // arithmetic can hide a negative cycle behind zero diagonal entries.
  for (auto i = m_begin; i != m_end; ++i) {
    N& x_i_i = (*i)[i.index()];
    if (sgn(x_i_i) < 0) {
      x.set_empty();
      return;
    }
    else {
      PPL_ASSERT(sgn(x_i_i) == 0);
      // Restore PLUS_INFINITY on the main diagonal.
      assign_r(x_i_i, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }

  // Step 2: we enforce the strong coherence.
  x.strong_coherence_assign();
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    x.check_rounded_feasibility();
    if (x.marked_empty()) {
      return;
    }
  }
  // The octagon is not empty and it is now strongly closed.
  x.set_strongly_closed();
}

/*!
  @satisfies PPL-SPEC-001222 */
template <typename T>
void
Octagonal_Shape<T>::time_elapse_assign(const Octagonal_Shape& y) {
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("time_elapse_assign(y)", y);
  }
  if (marked_empty() || y.marked_empty()) {
    set_empty();
    return;
  }
  if (space_dim == 0) {
    return;
  }

  if constexpr (std::numeric_limits<T>::is_exact
                && !std::numeric_limits<T>::is_bounded) {
    strong_closure_assign();
    y.strong_closure_assign();
    if (marked_empty() || y.marked_empty()) {
      set_empty();
      return;
    }
    auto rate = y.matrix.element_begin();
    for (auto state = matrix.element_begin(), end = matrix.element_end();
         state != end; ++state, ++rate) {
      // A support stays finite precisely for a nonpositive rate support.
      // Integer closure rounds half-sums upward; this preserves their
      // comparison with zero as well as the least integral state bound.
      // Read each rate before overwriting its possibly aliased state bound.
      if (sgn(*rate) > 0) {
        assign_r(*state, PLUS_INFINITY, ROUND_NOT_NEEDED);
      }
    }
    // Retained normals are closed under both path addition and unary
    // half-sums, so the resulting matrix remains strongly closed.
  }
  else {
    using namespace Implementation::Shape_Congruence_Queries;
    const dimension_type size = matrix.num_rows();
    const auto x_bound = [&](dimension_type i, dimension_type j) -> const N& {
      return matrix_at(i, j);
    };
    const auto y_bound = [&](dimension_type i, dimension_type j) -> const N& {
      return y.matrix_at(i, j);
    };
    PPL_DIRTY_TEMP(mpq_class, weight);
    PPL_DIRTY_TEMP(mpq_class, candidate);
    const auto x_feasible
      = exact_feasible_potential(size, x_bound, weight, candidate);
    const auto y_feasible
      = exact_feasible_potential(size, y_bound, weight, candidate);
    if (!x_feasible.feasible || !y_feasible.feasible) {
      set_empty();
      return;
    }
    // Cache only the unary distances, then stream the shortest-path rows.
    // Exact signed support is min(d(i,j), (d(i,ci)+d(cj,j))/2).
    // Coordinates remain real even with integer stored bounds; halve the
    // sum exactly before comparing its sign or rounding a state support.
    /*
      Collects exact distances to opposite signed nodes.

      Reads shortest-path rows one at a time and retains only unary
      distances and reachability, keeping rational workspace linear in the
      number of nodes.
    */
    const auto unary_distances = [&](const auto& get_bound,
                                     const auto& potential) {
      Exact_Distances unary;
      unary.value.resize(size);
      unary.reached.resize(size);
      for (dimension_type i = 0; i < size; ++i) {
        const auto row = exact_shortest_paths(size, get_bound, potential, i,
                                              weight, candidate);
        unary.reached[i] = row.reached[i ^ 1];
        if (unary.reached[i]) {
          unary.value[i] = row.value[i ^ 1];
        }
      }
      return unary;
    };
    const auto x_unary = unary_distances(x_bound, x_feasible.potential);
    const auto y_unary = unary_distances(y_bound, y_feasible.potential);
    /*
      Computes an exact signed support from path and unary distances.

      Takes the minimum of the ordinary path bound and the coherent two-
      unary half-sum when available. Returns whether a finite support
      exists; the caller rounds only the completed state support.
    */
    const auto support = [&](const Exact_Distances& row,
                             const Exact_Distances& unary,
                             dimension_type i, dimension_type j,
                             mpq_class& out) {
      bool finite = row.reached[j];
      if (finite) {
        out = row.value[j];
      }
      if (unary.reached[i] && unary.reached[j ^ 1]) {
        candidate = (unary.value[i] + unary.value[j ^ 1]) / 2;
        if (!finite || (candidate < out)) {
          out = candidate;
        }
        finite = true;
      }
      return finite;
    };
    Octagonal_Shape result(space_dim);
    PPL_DIRTY_TEMP(mpq_class, bound);
    for (dimension_type i = 0; i < size; ++i) {
      const auto rates
        = exact_shortest_paths(size, y_bound, y_feasible.potential, i,
                               weight, candidate);
      const auto states
        = exact_shortest_paths(size, x_bound, x_feasible.potential, i,
                               weight, candidate);
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        if (i != j && support(rates, y_unary, i, j, bound) && bound <= 0
            && support(states, x_unary, i, j, bound)) {
          assign_r(result.matrix[i][j], bound, ROUND_UP);
        }
      }
    }
    // Every retained bound is the least outward representation of its
    // exact support. No rounded closure candidate can improve it.
    // Auxiliary rational storage is linear in the number of signed nodes.
    result.set_strongly_closed();
    m_swap(result);
  }
  PPL_ASSERT(OK());
}

/*! Checks exact feasibility when rounded closure cannot certify consistency.
    @satisfies PPL-SPEC-001146
*/
template <typename T>
void
Octagonal_Shape<T>::check_rounded_feasibility() {
  // Failure of a native potential test is inconclusive for bounded or inexact
  // carriers; only the exact graph test can establish emptiness.
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    using namespace Implementation::Shape_Congruence_Queries;
    const auto get_bound = [&](dimension_type row,
                               dimension_type column) -> const N& {
      return matrix_at(row, column);
    };
    const dimension_type size = matrix.num_rows();
    if (!has_feasible_potential<N>(size, get_bound)) {
      if (!exact_feasible_potential(size, get_bound).feasible) {
        set_empty();
      }
    }
  }
}

/*! Combines doubled unary bounds into outward signed binary bounds.
    @satisfies PPL-SPEC-001146
*/
template <typename T>
void
Octagonal_Shape<T>::strong_coherence_assign() {
  // The strong-coherence is: for every indexes i and j
  // m_i_j <= (m_i_ci + m_cj_j)/2
  // where ci = i + 1, if i is even number or
  //       ci = i - 1, if i is odd.
  // Ditto for cj.
  PPL_DIRTY_TEMP(N, semi_sum);
  for (auto i_iter = matrix.row_begin(),
         i_end = matrix.row_end(); i_iter != i_end; ++i_iter) {
    typename OR_Matrix<N>::row_reference_type x_i = *i_iter;
    const dimension_type i = i_iter.index();
    using namespace Implementation::Octagonal_Shapes;
    const N& x_i_ci = x_i[coherent_index(i)];
    // Avoid to do unnecessary sums.
    if (!is_plus_infinity(x_i_ci)) {
      for (dimension_type j = 0, rs_i = i_iter.row_size();
           j < rs_i; ++j) {
        if (i != j) {
          const auto x_cj = matrix[coherent_index(j)];
          const N& x_cj_j = x_cj[j];
          if (!is_plus_infinity(x_cj_j)) {
            if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                          && std::numeric_limits<coefficient_type_base>::is_bounded) {
              finite_upward_average_assign(semi_sum, x_i_ci, x_cj_j);
            }
            else {
              add_assign_r(semi_sum, x_i_ci, x_cj_j, ROUND_UP);
              div_2exp_assign_r(semi_sum, semi_sum, 1, ROUND_UP);
            }
            min_assign(x_i[j], semi_sum);
          }
        }
      }
    }
  }
}

/*! Decides integer feasibility from doubled unary bounds after strong closure.
    @satisfies PPL-SPEC-001155
*/
template <typename T>
bool
Octagonal_Shape<T>::tight_coherence_would_make_empty() const {
  PPL_ASSERT(std::numeric_limits<N>::is_integer);
  PPL_ASSERT(marked_strongly_closed());
  for (dimension_type i = 0; i < (2*space_dim); i += 2) {
    const dimension_type ci = i + 1;
    const auto mat_i = matrix[i];
    const N& mat_i_ci = mat_i[ci];
    if (!is_plus_infinity(mat_i_ci)
        // Check for oddness of `mat_i_ci'.
        && !is_even(mat_i_ci)
        // Check for zero-equivalence of `i' and `ci'.
        && is_additive_inverse(mat_i_ci, matrix[ci][i])) {
      return true;
    }
  }
  return false;
}

/*! Computes the integer-point tight closure used by exact integer unions.
    @satisfies PPL-SPEC-001174
*/
template <typename T>
void
Octagonal_Shape<T>::tight_closure_assign() {
  static_assert(std::numeric_limits<T>::is_integer,
                "Octagonal_Shape<T>::tight_closure_assign():"
                " T in not an integer datatype.");
  // Nonempty exact-union operands are already strongly closed. Reuse
  // that cache; an empty-operand path can still supply an unclosed input.
  strong_closure_assign();
  if (marked_empty()) {
    return;
  }
  if (tight_coherence_would_make_empty()) {
    set_empty();
  }
  else {
    // Tighten the unary constraints.
    bool tightened = false;
    PPL_DIRTY_TEMP(N, temp_one);
    assign_r(temp_one, 1, ROUND_NOT_NEEDED);
    for (dimension_type i = 0; i < (2*space_dim); i += 2) {
      const dimension_type ci = i + 1;
      N& mat_i_ci = matrix[i][ci];
      if (!is_plus_infinity(mat_i_ci) && !is_even(mat_i_ci)) {
        sub_assign_r(mat_i_ci, mat_i_ci, temp_one, ROUND_UP);
        tightened = true;
      }
      N& mat_ci_i = matrix[ci][i];
      if (!is_plus_infinity(mat_ci_i) && !is_even(mat_ci_i)) {
        sub_assign_r(mat_ci_i, mat_ci_i, temp_one, ROUND_UP);
        tightened = true;
      }
    }
    // A strongly closed matrix with even unary bounds is already tight.
    // Propagate only when a unary bound has actually changed.
    if (tightened) {
      strong_coherence_assign();
    }
  }
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>
::incremental_strong_closure_assign(const Variable var) const {
  // `var' should be one of the dimensions of the octagon.
  if (var.id() >= space_dim) {
    throw_dimension_incompatible("incremental_strong_closure_assign(v)",
                                 var.id());
  }

  // Do something only if necessary.
  if (marked_empty() || marked_strongly_closed()) {
    return;
  }

  Octagonal_Shape& x = const_cast<Octagonal_Shape<T>&>(*this);

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;

  const row_iterator m_begin = x.matrix.row_begin();
  const row_iterator m_end = x.matrix.row_end();

  // Fill the main diagonal with zeros.
  for (auto i = m_begin; i != m_end; ++i) {
    PPL_ASSERT(is_plus_infinity((*i)[i.index()]));
    assign_r((*i)[i.index()], 0, ROUND_NOT_NEEDED);
  }

  // Using the incremental Floyd-Warshall algorithm.
  // Step 1: Improve all constraints on variable `var'.
  const dimension_type v = 2*var.id();
  const dimension_type cv = v + 1;
  row_iterator v_iter = m_begin + v;
  row_iterator cv_iter = v_iter + 1;
  row_reference x_v = *v_iter;
  row_reference x_cv = *cv_iter;
  const dimension_type rs_v = v_iter.row_size();
  const dimension_type n_rows = x.matrix.num_rows();
  PPL_DIRTY_TEMP(N, sum);
  using namespace Implementation::Octagonal_Shapes;
  for (auto k_iter = m_begin; k_iter != m_end; ++k_iter) {
    const dimension_type k = k_iter.index();
    const dimension_type ck = coherent_index(k);
    const dimension_type rs_k = k_iter.row_size();
    row_reference x_k = *k_iter;
    row_reference x_ck = ((k % 2) != 0) ? *(k_iter-1) : *(k_iter + 1);

    for (auto i_iter = m_begin; i_iter != m_end; ++i_iter) {
      const dimension_type i = i_iter.index();
      const dimension_type ci = coherent_index(i);
      const dimension_type rs_i = i_iter.row_size();
      row_reference x_i = *i_iter;
      row_reference x_ci = ((i % 2) != 0) ? *(i_iter-1) : *(i_iter + 1);

      const N& x_i_k = (k < rs_i) ? x_i[k] : x_ck[ci];
      if (!is_plus_infinity(x_i_k)) {
        const N& x_k_v = (v < rs_k) ? x_k[v] : x_cv[ck];
        if (!is_plus_infinity(x_k_v)) {
          add_assign_r(sum, x_i_k, x_k_v, ROUND_UP);
          N& x_i_v = (v < rs_i) ? x_i[v] : x_cv[ci];
          min_assign(x_i_v, sum);
        }
        const N& x_k_cv = (cv < rs_k) ? x_k[cv] : x_v[ck];
        if (!is_plus_infinity(x_k_cv)) {
          add_assign_r(sum, x_i_k, x_k_cv, ROUND_UP);
          N& x_i_cv = (cv < rs_i) ? x_i[cv] : x_v[ci];
          min_assign(x_i_cv, sum);
        }
      }
      const N& x_k_i = (i < rs_k) ? x_k[i] : x_ci[ck];
      if (!is_plus_infinity(x_k_i)) {
        const N& x_v_k = (k < rs_v) ? x_v[k] : x_ck[cv];
        if (!is_plus_infinity(x_v_k)) {
          N& x_v_i = (i < rs_v) ? x_v[i] : x_ci[cv];
          add_assign_r(sum, x_v_k, x_k_i, ROUND_UP);
          min_assign(x_v_i, sum);
        }
        const N& x_cv_k = (k < rs_v) ? x_cv[k] : x_ck[v];
        if (!is_plus_infinity(x_cv_k)) {
          N& x_cv_i = (i < rs_v) ? x_cv[i] : x_ci[v];
          add_assign_r(sum, x_cv_k, x_k_i, ROUND_UP);
          min_assign(x_cv_i, sum);
        }
      }

    }
  }

  // Step 2: improve the other bounds by using the precise bounds
  // for the constraints on `var'.
  for (auto i_iter = m_begin; i_iter != m_end; ++i_iter) {
    const dimension_type i = i_iter.index();
    const dimension_type ci = coherent_index(i);
    const dimension_type rs_i = i_iter.row_size();
    row_reference x_i = *i_iter;
    const N& x_i_v = (v < rs_i) ? x_i[v] : x_cv[ci];
    for (dimension_type j = 0; j < n_rows; ++j) {
      const dimension_type cj = coherent_index(j);
      row_reference x_cj = *(m_begin + cj);
      N& x_i_j = (j < rs_i) ? x_i[j] : x_cj[ci];
      if (!is_plus_infinity(x_i_v)) {
        const N& x_v_j = (j < rs_v) ? x_v[j] : x_cj[cv];
        if (!is_plus_infinity(x_v_j)) {
          add_assign_r(sum, x_i_v, x_v_j, ROUND_UP);
          min_assign(x_i_j, sum);
        }
      }
      const N& x_i_cv = (cv < rs_i) ? x_i[cv] : x_v[ci];
      if (!is_plus_infinity(x_i_cv)) {
        const N& x_cv_j = (j < rs_v) ? x_cv[j] : x_cj[v];
        if (!is_plus_infinity(x_cv_j)) {
          add_assign_r(sum, x_i_cv, x_cv_j, ROUND_UP);
          min_assign(x_i_j, sum);
        }
      }
    }
  }

  // A negative diagonal entry proves emptiness. Rounded or saturated
  // arithmetic can hide a negative cycle behind zero diagonal entries.
  for (auto i = m_begin; i != m_end; ++i) {
    N& x_i_i = (*i)[i.index()];
    if (sgn(x_i_i) < 0) {
      x.set_empty();
      return;
    }
    else {
      // Restore PLUS_INFINITY on the main diagonal.
      PPL_ASSERT(sgn(x_i_i) == 0);
      assign_r(x_i_i, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }

  // Step 3: we enforce the strong coherence.
  x.strong_coherence_assign();
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    x.check_rounded_feasibility();
    if (x.marked_empty()) {
      return;
    }
  }
  // The octagon is not empty and it is now strongly closed.
  x.set_strongly_closed();
}

/*! Builds signed zero-equivalence cycles for defining-row selection.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
void
Octagonal_Shape<T>
::compute_successors(std::vector<dimension_type>& successor) const {
  PPL_ASSERT(!marked_empty() && marked_strongly_closed());
  PPL_ASSERT(successor.size() == 0);
  // Variables are ordered according to their index.
  // The vector `successor' is used to indicate which variable
  // immediately follows a given one in the corresponding equivalence class.
  const dimension_type successor_size = matrix.num_rows();
  // Initially, each variable is successor of its own zero-equivalence class.
  successor.reserve(successor_size);
  for (dimension_type i = 0; i < successor_size; ++i) {
    successor.push_back(i);
  }
  // Now compute actual successors.
  for (dimension_type i = successor_size; i-- > 0; )  {
    typename OR_Matrix<N>::const_row_iterator i_iter = matrix.row_begin() + i;
    typename OR_Matrix<N>::const_row_reference_type m_i = *i_iter;
    typename OR_Matrix<N>::const_row_reference_type m_ci
      = ((i % 2) != 0) ? *(i_iter-1) : *(i_iter + 1);
    for (dimension_type j = 0; j < i; ++j) {
      using namespace Implementation::Octagonal_Shapes;
      dimension_type cj = coherent_index(j);
      if (is_additive_inverse(m_ci[cj], m_i[j])) {
        // Choose as successor the variable having the greatest index.
        successor[j] = i;
      }
    }
  }
}

/*! Finds signed zero-equivalence class leaders for affine dimension and equalities.
    @satisfies PPL-SPEC-001153
    @satisfies PPL-SPEC-001154
*/
template <typename T>
void
Octagonal_Shape<T>
::compute_leaders(std::vector<dimension_type>& leaders) const {
  PPL_ASSERT(!marked_empty() && marked_strongly_closed());
  PPL_ASSERT(leaders.size() == 0);
  // Variables are ordered according to their index.
  // The vector `leaders' is used to indicate the smallest variable
  // that belongs to the corresponding equivalence class.
  const dimension_type leader_size = matrix.num_rows();
  // Initially, each variable is leader of its own zero-equivalence class.
  leaders.reserve(leader_size);
  for (dimension_type i = 0; i < leader_size; ++i) {
    leaders.push_back(i);
  }
  // Now compute actual leaders.
  for (auto i_iter = matrix.row_begin(),
         matrix_row_end = matrix.row_end();
       i_iter != matrix_row_end; ++i_iter) {
    typename OR_Matrix<N>::const_row_reference_type m_i = *i_iter;
    dimension_type i = i_iter.index();
    typename OR_Matrix<N>::const_row_reference_type m_ci
      = ((i % 2) != 0) ? *(i_iter-1) : *(i_iter + 1);
    for (dimension_type j = 0; j < i; ++j) {
      using namespace Implementation::Octagonal_Shapes;
      dimension_type cj = coherent_index(j);
      if (is_additive_inverse(m_ci[cj], m_i[j])) {
        // Choose as leader the variable having the smaller index.
        leaders[i] = leaders[j];
      }
    }
  }
}

/*! Classifies complementary equality cycles for defining-row selection.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
void
Octagonal_Shape<T>
::compute_leaders(std::vector<dimension_type>& successor,
                  std::vector<dimension_type>& no_sing_leaders,
                  bool& exist_sing_class,
                  dimension_type& sing_leader) const {
  // Use equality-class leaders to visit each class once, distinguishing
  // classes that also contain the complementary signed coordinate.
  PPL_ASSERT(!marked_empty() && marked_strongly_closed());
  PPL_ASSERT(no_sing_leaders.size() == 0);
  dimension_type successor_size = successor.size();
  std::deque<bool> dealt_with(successor_size, false);
  for (dimension_type i = 0; i < successor_size; ++i) {
    dimension_type next_i = successor[i];
    if (!dealt_with[i]) {
      // The index is a leader.
      // Now check if it is a leader of a singular class or not.
      using namespace Implementation::Octagonal_Shapes;
      if (next_i == coherent_index(i)) {
        exist_sing_class = true;
        sing_leader = i;
      }
      else {
        no_sing_leaders.push_back(i);
      }
    }
    // The following index is not a leader.
    dealt_with[next_i] = true;
  }
}

/*! Removes redundant bounds while retaining the represented real set.
  @satisfies PPL-SPEC-001154
  @satisfies PPL-SPEC-001216
*/
template <typename T>
void
Octagonal_Shape<T>::strong_reduction_assign() const {
  // Zero-dimensional octagonal shapes are necessarily reduced.
  if (space_dim == 0) {
    return;
  }
  strong_closure_assign();
  // If `*this' is empty, then there is nothing to reduce.
  if (marked_empty()) {
    return;
  }
  // Detect non-redundant constraints.
  std::vector<Bit_Row> non_red;
  non_redundant_matrix_entries(non_red);

  // Throw away redundant constraints.
  Octagonal_Shape<T>& x = const_cast<Octagonal_Shape<T>&>(*this);
  const auto remove_redundant = [&]() {
    typename OR_Matrix<N>::element_iterator x_i = x.matrix.element_begin();
    for (dimension_type i = 0; i < (2 * space_dim); ++i) {
      const Bit_Row& non_red_i = non_red[i];
      for (dimension_type j = 0,
             j_end = OR_Matrix<N>::row_size(i); j < j_end; ++j, ++x_i) {
        if (!non_red_i[j]) {
          assign_r(*x_i, PLUS_INFINITY, ROUND_NOT_NEEDED);
        }
      }
    }
    x.reset_strongly_closed();
  };
#ifndef NDEBUG
  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded
                || std::numeric_limits<coefficient_type_base>::is_integer) {
    PPL_ASSERT(is_rounded_reduction_valid(non_red));
    remove_redundant();
  }
  else {
    const Octagonal_Shape x_copy_before(x);
    remove_redundant();
    const Octagonal_Shape x_copy_after(x);
    PPL_ASSERT(x_copy_before == x_copy_after);
    PPL_ASSERT(x.is_strongly_reduced());
  }
  PPL_ASSERT(x.OK());
#else
  remove_redundant();
#endif
}

/*! Certifies a defining irredundant subset without relying on rounded equality.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
template <typename Redundancy>
bool
Octagonal_Shape<T>::native_strict_reduction_certificate(
  Redundancy& mask) const {
#if defined(__SIZEOF_INT128__)
  // Extended floating mantissas need a wider common dyadic scale. Other
  // coefficient types retain the ordinary 64-bit hardware path.
  constexpr bool wide_word =
    !std::numeric_limits<coefficient_type_base>::is_integer
    && std::numeric_limits<coefficient_type_base>::digits
         > (static_cast<int>(float_ieee754_double::MANTISSA_BITS) + 1)
    && std::numeric_limits<__int128_t>::is_specialized
    && std::numeric_limits<__uint128_t>::is_specialized;
  using Word =
    typename std::conditional<wide_word, __int128_t, std::int64_t>::type;
  using UnsignedWord =
    typename std::conditional<wide_word, __uint128_t, std::uint64_t>::type;
#else
  using Word = std::int64_t;
  using UnsignedWord = std::uint64_t;
#endif
  constexpr unsigned word_bits = std::numeric_limits<UnsignedWord>::digits;
  const dimension_type size = matrix.num_rows();
  if (size == 0) {
    return false;
  }
  // Reject directly visible equality classes before allocating the exact
  // strong matrix. Hidden zero classes are checked after exact closure.
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if (i != j && !is_plus_infinity(matrix_at(i, j))
          && is_additive_inverse(matrix_at(i, j), matrix_at(j, i))) {
        return false;
      }
    }
  }
  // The full temporary matrices can exceed the packed matrix capacity.
  // Explicit allocators avoid GCC 14/15 C++20 -Wall trait recursion.
  if (size > std::vector<Word>(std::allocator<Word>()).max_size() / size) {
    return false;
  }
  // Exact ordinary distances of the original graph at one dyadic scale.
  const std::size_t entries = static_cast<std::size_t>(size) * size;
  const Word infinity = std::numeric_limits<Word>::max();
  std::vector<Word> lower(entries, infinity);
  // Convert each packed finite bound exactly once. Coherent logical entries
  // share the cached value; the numerator and denominator exponent suffice
  // to determine a common binary scale without a rational matrix.
  std::vector<std::size_t> physical_offsets(
    static_cast<std::size_t>(size) + 1, 0);
  for (dimension_type i = 0; i < size; ++i) {
    const std::size_t row_size = OR_Matrix<N>::row_size(i);
    if ((row_size > std::vector<Word>(std::allocator<Word>()).max_size()
                     - physical_offsets[i])
        || (row_size > (std::vector<mp_bitcnt_t>(
                        std::allocator<mp_bitcnt_t>()).max_size()
                        - physical_offsets[i]))) {
      return false;
    }
    physical_offsets[i + 1] = physical_offsets[i] + row_size;
  }
  std::vector<Word> physical_bounds(physical_offsets[size]);
  std::vector<mp_bitcnt_t> exponents(physical_offsets[size]);
  mp_bitcnt_t scale = 0;
  PPL_DIRTY_TEMP(mpq_class, exact_bound);
  const UnsignedWord positive_limit =
    static_cast<UnsignedWord>(std::numeric_limits<Word>::max());
  const auto signed_magnitude = [&](UnsignedWord magnitude, bool negative) {
    // The most negative signed value has one extra magnitude. Represent that
    // case directly rather than narrowing its positive magnitude and negating it.
    if (negative && magnitude == positive_limit + 1) {
      return std::numeric_limits<Word>::min();
    }
    const Word value = static_cast<Word>(magnitude);
    return negative ? -value : value;
  };
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      const N& bound = matrix_at(i, j);
      if ((i == j) || is_plus_infinity(bound)) {
        continue;
      }
      const std::size_t index = physical_offsets[i] + j;
      // -E> deliberate B.NOMAGICC :NATIVE_BOUND_WIDTH The condition checks binary value-bit precision.
      if constexpr (std::is_floating_point<coefficient_type_base>::value
                    && std::numeric_limits<coefficient_type_base>::radix == 2
                    && std::numeric_limits<coefficient_type_base>::digits
         > (static_cast<int>(float_ieee754_double::MANTISSA_BITS) + 1)
                    && std::numeric_limits<coefficient_type_base>::digits <= 64) { // -E> L:NATIVE_BOUND_WIDTH
        // Native floating scalar conversion.
        /*
          Converts a finite binary floating bound to a signed dyadic
          numerator.

          Separates the exact significand and exponent, removes powers of
          two, and checks word range before every shift or signed
          conversion. Returns false for unsupported values or scale rather
          than accepting an inexact bound.
        */
        const auto convert_bound = [&](const N& value_bound,
                                       Word& numerator_value,
                                       mp_bitcnt_t& denominator_exponent) {
          using F = coefficient_type_base;
          const F value = raw_value(value_bound);
          if (!std::isfinite(value)) {
            return false;
          }
          if (value == 0) {
            numerator_value = 0;
            denominator_exponent = 0;
            return true;
          }
          const bool negative = value < 0;
          const F absolute = negative ? -value : value;
          int exponent = 0;
          const F mantissa = std::frexp(absolute, &exponent);
          const F significand =
            std::ldexp(mantissa, std::numeric_limits<F>::digits);
          // Both operations are exact. Check the unsigned cast's open bound.
          // Exclusive upper bound for a nonnegative 64-bit significand.
          constexpr long double uint64_exclusive_limit = 0x1p64L;
          if (!(significand > 0
                && significand < static_cast<F>(uint64_exclusive_limit))) {
            return false;
          }
          std::uint64_t native_magnitude =
            static_cast<std::uint64_t>(significand);
          if (native_magnitude == 0) {
            return false;
          }
          const unsigned zeros = Implementation::first_one(native_magnitude);
          native_magnitude >>= zeros;
          // Promote before any shift or comparison at the selected word width.
          UnsignedWord magnitude = static_cast<UnsignedWord>(native_magnitude);
          if (std::int64_t(exponent) < std::numeric_limits<std::int64_t>::min()
                                        + std::numeric_limits<F>::digits) {
            return false;
          }
          const std::int64_t power = std::int64_t(exponent)
            - std::numeric_limits<F>::digits + std::int64_t(zeros);
          const UnsignedWord limit =
            positive_limit + static_cast<unsigned>(negative);
          if (power >= 0) {
            if ((power >= word_bits)
                || (magnitude > (limit >> static_cast<unsigned>(power)))) {
              return false;
            }
            magnitude <<= static_cast<unsigned>(power);
            denominator_exponent = 0;
          }
          else {
            const std::uint64_t denominator_power = std::uint64_t(0)
              - static_cast<std::uint64_t>(power);
            if (denominator_power > std::numeric_limits<mp_bitcnt_t>::max()) {
              return false;
            }
            denominator_exponent = static_cast<mp_bitcnt_t>(denominator_power);
          }
          if (magnitude > limit) {
            return false;
          }
          numerator_value = signed_magnitude(magnitude, negative);
          return true;
        };
        if (!convert_bound(bound, physical_bounds[index], exponents[index])) {
          return false;
        }
      }
      else {
        assign_r(exact_bound, bound, ROUND_NOT_NEEDED);
        mpz_srcptr denominator = mpq_denref(exact_bound.get_mpq_t());
        if (mpz_popcount(denominator) != 1) {
          return false;
        }
        mpz_srcptr numerator = mpq_numref(exact_bound.get_mpq_t());
        if (mpz_sizeinbase(numerator, 2) > word_bits) {
          return false;
        }
        UnsignedWord magnitude = 0;
        size_t words = 0;
        mpz_export(&magnitude, &words, 1, sizeof(magnitude), 0, 0, numerator);
        const bool negative = (::sgn(exact_bound) < 0);
        if ((words > 1) || (magnitude > positive_limit + unsigned(negative))) {
          return false;
        }
        physical_bounds[index] = signed_magnitude(magnitude, negative);
        exponents[index] = mpz_scan1(denominator, 0);
      }
      scale = std::max(scale, exponents[index]);
    }
  }
  // Every shift is unsigned and guarded before execution. In particular,
  // neither signed negation of the minimum word value nor a shift by the
  // word width is evaluated.
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if ((i == j) || is_plus_infinity(matrix_at(i, j))) {
        continue;
      }
      const std::size_t index = physical_offsets[i] + j;
      const Word value = physical_bounds[index];
      const bool negative = value < 0;
      UnsignedWord magnitude = negative
        ? (UnsignedWord(0) - static_cast<UnsignedWord>(value))
        : static_cast<UnsignedWord>(value);
      const mp_bitcnt_t shift = scale - exponents[index];
      const UnsignedWord limit =
        positive_limit + static_cast<unsigned>(negative);
      if (magnitude != 0) {
        if ((shift >= word_bits) || (magnitude > (limit >> shift))) {
          return false;
        }
        magnitude <<= shift;
      }
      physical_bounds[index] = signed_magnitude(magnitude, negative);
      // The maximum word value is reserved for infinity, including in
      // unretained bounds.
      if (physical_bounds[index] == infinity) {
        return false;
      }
    }
  }
  const auto cached_bound = [&](dimension_type i, dimension_type j) {
    if (j < OR_Matrix<N>::row_size(i)) {
      return physical_bounds[physical_offsets[i] + j];
    }
    return physical_bounds[physical_offsets[j ^ 1] + (i ^ 1)];
  };
  /*
    Adds finite scaled words only when overflow and sentinel collision are
    absent.

    Returns false for an overflowing sum before evaluating it. A
    representable sum equal to the reserved maximum sentinel is also
    rejected, after assigning that sum.
  */
  const auto checked_sum = [](Word a, Word b, Word& sum_result) {
    const Word max = std::numeric_limits<Word>::max();
    const Word min = std::numeric_limits<Word>::min();
    if ((b > 0 && a > max - b) || (b < 0 && a < min - b)) {
      return false;
    }
    sum_result = a + b;
    // A finite sum equal to the sentinel must take the exact fallback.
    return sum_result != max;
  };
  const auto pos = [size](dimension_type i, dimension_type j) {
    return (std::size_t(i) * size) + j;
  };
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < size; ++j) {
      const std::size_t index = pos(i, j);
      if (i == j) {
        lower[index] = 0;
      }
      else if (!is_plus_infinity(matrix_at(i, j))) {
        lower[index] = cached_bound(i, j);
      }
      else {
        // An infinite matrix entry keeps the initialized lower-bound sentinel.
      }
    }
  }
  // A complete graph permits a branch-free inner loop after range and
  // exact feasibility checks. Direct reverse edges bound every shortest path.
  const Word hot_limit = (infinity - 1) / 2;
  bool complete_bounded = true;
  for (const Word bound : lower) {
    if ((bound > hot_limit) || (bound < -hot_limit)) {
      complete_bounded = false;
      break;
    }
  }
  if (complete_bounded) {
    std::vector<Word> potential(size, 0);
    for (dimension_type i = 0; i < size; ++i) {
      const Word* const row_i = &lower[pos(i, 0)];
      for (dimension_type j = 0; j < size; ++j) {
        potential[j] = std::min(potential[j], row_i[j]);
      }
    }
    for (dimension_type i = 0; (i < size) && complete_bounded; ++i) {
      const Word* const row_i = &lower[pos(i, 0)];
      for (dimension_type j = 0; j < size; ++j) {
        // Both potentials lie in [-hot_limit,0], so subtraction fits.
        if (potential[j] - potential[i] > row_i[j]) {
          complete_bounded = false;
          break;
        }
      }
    }
  }
  if (complete_bounded) {
    // A single physical triangle pass can both certify exact native strong
    // closure and select its facets, avoiding a second full Floyd closure.
    Redundancy canonical_mask(size);
    bool canonical = true;
    for (dimension_type i = 0; (i < size) && canonical; ++i) {
      for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
        if (i == j) {
          continue;
        }
        const Word bound = lower[pos(i, j)];
        if (bound + lower[pos(j, i)] <= 0) {
          canonical = false;
          break;
        }
        bool essential = true;
        if (j != (i ^ 1)) {
          const Word half = lower[pos(i, i ^ 1)]
                                    + lower[pos(j ^ 1, j)];
          if (half < bound + bound) {
            canonical = false;
            break;
          }
          essential = half != bound + bound;
        }
        for (dimension_type k = 0; k < size; ++k) {
          if ((k == i) || (k == j)) {
            continue;
          }
          const Word path = lower[pos(i, k)] + lower[pos(k, j)];
          if (path < bound) {
            canonical = false;
            break;
          }
          if (path == bound) {
            essential = false;
          }
        }
        if (!canonical) {
          break;
        }
        if (essential) {
          canonical_mask[i].set(j);
        }
      }
    }
    if (canonical) {
      mask.swap(canonical_mask);
      return true;
    }
  }
  if (complete_bounded) {
    for (dimension_type k = 0; k < size; ++k) {
      const Word* const row_k = &lower[pos(k, 0)];
      if (row_k[k] < 0) {
        return false;
      }
      for (dimension_type i = 0; i < size; ++i) {
        Word* const row_i = &lower[pos(i, 0)];
        const Word left = row_i[k];
        for (dimension_type j = 0; j < size; ++j) {
          const Word sum = left + row_k[j];
          row_i[j] = std::min(row_i[j], sum);
        }
      }
    }
  }
  else {
    for (dimension_type k = 0; k < size; ++k) {
      const Word* const row_k = &lower[pos(k, 0)];
      if (row_k[k] < 0) {
        return false;
      }
      for (dimension_type i = 0; i < size; ++i) {
        Word* const row_i = &lower[pos(i, 0)];
        const Word left = row_i[k];
        if (left == infinity) {
          continue;
        }
        const Word low = (left < 0)
          ? (std::numeric_limits<Word>::min() - left)
          : std::numeric_limits<Word>::min();
        const Word high = (left > 0) ? (infinity - left) : infinity;
        for (dimension_type j = 0; j < size; ++j) {
          const Word right = row_k[j];
          if (right == infinity) {
            continue;
          }
          // Limits include signed overflow and the reserved infinity sentinel.
          if ((right < low) || (right >= high)) {
            return false;
          }
          const Word sum = left + right;
          if (sum < row_i[j]) {
            row_i[j] = sum;
          }
        }
      }
    }
  }
  // Build the exact strong matrix at twice the common dyadic scale.
  // Snapshot ordinary unary distances before overwriting ordinary cells.
  std::vector<Word> unary(size);
  for (dimension_type i = 0; i < size; ++i) {
    unary[i] = lower[pos(i, i ^ 1)];
  }
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < size; ++j) {
      Word strong = infinity;
      if (lower[pos(i, j)] != infinity
          && !checked_sum(lower[pos(i, j)], lower[pos(i, j)], strong)) {
        return false;
      }
      if (unary[i] != infinity && unary[j ^ 1] != infinity) {
        Word half_sum;
        if (!checked_sum(unary[i], unary[j ^ 1], half_sum)) {
          return false;
        }
        if (half_sum < strong) {
          strong = half_sum;
        }
      }
      lower[pos(i, j)] = strong;
    }
  }
  for (dimension_type i = 0; i < size; ++i) {
    if (lower[pos(i, i)] < 0) {
      return false;
    }
    for (dimension_type j = 0; j < i; ++j) {
      if (lower[pos(i, j)] != infinity && lower[pos(j, i)] != infinity) {
        Word cycle;
        if (!checked_sum(lower[pos(i, j)], lower[pos(j, i)], cycle)
            || (cycle <= 0)) {
          return false;
        }
      }
    }
  }
  // Without zero classes the octagon is full-dimensional. Strict triangle
  // and strong-half margins identify exactly its original facet bounds.
  Redundancy selected(size);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < OR_Matrix<N>::row_size(i); ++j) {
      if ((i == j) || is_plus_infinity(matrix_at(i, j))) {
        continue;
      }
      const Word canonical = lower[pos(i, j)];
      Word original;
      if (!checked_sum(cached_bound(i, j), cached_bound(i, j), original)) {
        return false;
      }
      if (original != canonical) {
        continue;
      }
      if (j != (i ^ 1) && unary[i] != infinity && unary[j ^ 1] != infinity) {
        Word half_sum;
        if (!checked_sum(unary[i], unary[j ^ 1], half_sum)) {
          return false;
        }
        if (half_sum <= canonical) {
          continue;
        }
      }
      bool essential = true;
      for (dimension_type k = 0; k < size; ++k) {
        if ((k == i) || (k == j) || (lower[pos(i, k)] == infinity)
            || (lower[pos(k, j)] == infinity)) {
          continue;
        }
        Word path;
        if (!checked_sum(lower[pos(i, k)], lower[pos(k, j)], path)) {
          return false;
        }
        if (path <= canonical) {
          essential = false;
          break;
        }
      }
      if (essential) {
        selected[i].set(j);
      }
    }
  }
  mask.swap(selected);
  return true;
}

/*! Selects defining entries through exact or certified rounded reduction.
    @satisfies PPL-SPEC-001154
*/
template <typename T>
template <typename Redundancy>
void
Octagonal_Shape<T>
::non_redundant_matrix_entries(Redundancy& non_redundant) const {
  // Private method: the caller has to ensure the following.
  PPL_ASSERT(space_dim > 0 && !marked_empty() && marked_strongly_closed());
  PPL_ASSERT(non_redundant.empty());

  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded
                || std::numeric_limits<coefficient_type_base>::is_integer) {
    if (native_box_certificate()) {
      non_redundant.resize(2 * space_dim);
      for (dimension_type i = 0; i < (2 * space_dim); ++i) {
        if (!is_plus_infinity(matrix_at(i, i ^ 1))) {
          non_redundant[i].set(i ^ 1);
        }
      }
      return;
    }
    if (!native_affine_certificate()) {
      dimension_type forest_dimension;
      if (native_affine_forest_certificate_impl(nullptr, forest_dimension,
                                           &non_redundant)) {
        return;
      }
      constexpr bool unbounded_exact =
        std::numeric_limits<coefficient_type_base>::is_exact
        && !std::numeric_limits<coefficient_type_base>::is_bounded;
      if constexpr (!unbounded_exact) {
        if (native_strict_reduction_certificate(non_redundant)) {
          return;
        }
      }
      if (!native_exact_closure_certificate()) {
        if constexpr (unbounded_exact) {
          if (native_strict_reduction_certificate(non_redundant)) {
            return;
          }
        }
        compute_rounded_non_redundant_entries(non_redundant);
        return;
      }
    }
  }

  // Initialize `non_redundant' as if it was an OR_Matrix of booleans
  // (initially set to false).
  non_redundant.resize(2*space_dim);

  // Step 1: compute zero-equivalence classes.
  // Variables corresponding to indices `i' and `j' are zero-equivalent
  // if they lie on a zero-weight loop; since the matrix is strongly
  // closed, this happens if and only if matrix[i][j] == -matrix[ci][cj].
  std::vector<dimension_type> no_sing_leaders;
  dimension_type sing_leader = 0;
  bool exist_sing_class = false;
  std::vector<dimension_type> successor;
  compute_successors(successor);
  compute_leaders(successor, no_sing_leaders, exist_sing_class, sing_leader);
  const dimension_type num_no_sing_leaders = no_sing_leaders.size();


  // Step 2: flag redundant constraints in `redundancy'.
  // Go through non-singular leaders first.
  for (dimension_type li = 0; li < num_no_sing_leaders; ++li) {
    const dimension_type i = no_sing_leaders[li];
    using namespace Implementation::Octagonal_Shapes;
    const dimension_type ci = coherent_index(i);
    typename OR_Matrix<N>::const_row_reference_type
      m_i = *(matrix.row_begin() + i);
    if ((i % 2) == 0) {
      // Each positive equivalence class must have a single 0-cycle
      // connecting all equivalent variables in increasing order.
      // Note: by coherence assumption, the variables in the
      // corresponding negative equivalence class are
      // automatically connected.
      if (i != successor[i]) {
        dimension_type j = i;
        dimension_type next_j = successor[j];
        while (j != next_j) {
          non_redundant[next_j].set(j);
          j = next_j;
          next_j = successor[j];
        }
        const dimension_type cj = coherent_index(j);
        non_redundant[cj].set(ci);
      }
    }

    dimension_type rs_li = ((li % 2) != 0) ? li : (li + 1);
    // Check if the constraint is redundant.
    PPL_DIRTY_TEMP(N, tmp);
    for (dimension_type lj = 0 ; lj <= rs_li; ++lj) {
      const dimension_type j = no_sing_leaders[lj];
      const dimension_type cj = coherent_index(j);
      const N& m_i_j = m_i[j];
      const N& m_i_ci = m_i[ci];
      bool to_add = true;
      // Control if the constraint is redundant by strong-coherence,
      // that is:
      // m_i_j >= (m_i_ci + m_cj_j)/2,   where j != ci.
      if (j != ci) {
        add_assign_r(tmp, m_i_ci, matrix[cj][j], ROUND_UP);
        div_2exp_assign_r(tmp, tmp, 1, ROUND_UP);
        if (m_i_j >= tmp) {
          // The constraint is redundant.
          continue;
        }
      }
      // Control if the constraint is redundant by strong closure, that is
      // if there is a path from i to j (i = i_0, ... , i_n = j), such that
      // m_i_j = sum_{k=0}^{n-1} m_{i_k}_{i_(k + 1)}.
      // Since the octagon is already strongly closed, the above relation
      // is reduced to three case, in accordance with k, i, j inter-depend:
      // exit k such that
      // 1.) m_i_j >= m_i_k   + m_cj_ck,   if k < j < i; or
      // 2.) m_i_j >= m_i_k   + m_k,_j,    if j < k < i; or
      // 3.) m_i_j >= m_ck_ci + m_k_j,     if j < i < k.
      // Note: `i > j'.
      for (dimension_type lk = 0; lk < num_no_sing_leaders; ++lk) {
        const dimension_type k = no_sing_leaders[lk];
        if ((k != i) && (k != j)) {
          dimension_type ck = coherent_index(k);
          if (k < j) {
            // Case 1.
            add_assign_r(tmp, m_i[k], matrix[cj][ck], ROUND_UP);
          }
          else if (k < i) {
            // Case 2.
            add_assign_r(tmp, m_i[k], matrix[k][j], ROUND_UP);
          }
          else {
            // Case 3.
            add_assign_r(tmp, matrix[ck][ci], matrix[k][j], ROUND_UP);
          }
          // Checks if the constraint is redundant.
          if (m_i_j >= tmp) {
            to_add = false;
            break;
          }
        }
      }

      if (to_add) {
        // The constraint is not redundant.
        non_redundant[i].set(j);
      }
    }
  }

  // If there exist a singular equivalence class, then it must have a
  // single 0-cycle connecting all the positive and negative equivalent
  // variables.
  // Note: the singular class is not connected with the other classes.
  if (exist_sing_class) {
    non_redundant[sing_leader].set(sing_leader + 1);
    if (successor[sing_leader + 1] != (sing_leader + 1)) {
      dimension_type j = sing_leader;
      dimension_type next_j = successor[j + 1];
      while (next_j != (j + 1)) {
        non_redundant[next_j].set(j);
        j = next_j;
        next_j = successor[j + 1];
      }
      non_redundant[j + 1].set(j);
    }
    else {
      non_redundant[sing_leader + 1].set(sing_leader);
    }
  }
}

/*!
  @satisfies PPL-SPEC-001172
*/
template <typename T>
void
Octagonal_Shape<T>::upper_bound_assign(const Octagonal_Shape& y) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("upper_bound_assign(y)", y);
  }

  // The hull of an octagon `x' with an empty octagon is `x'.
  y.strong_closure_assign();
  if (y.marked_empty()) {
    return;
  }
  strong_closure_assign();
  if (marked_empty()) {
    *this = y;
    return;
  }

  // The oct-hull is obtained by computing maxima.
  typename OR_Matrix<N>::const_element_iterator j = y.matrix.element_begin();
  for (auto i = matrix.element_begin(),
         matrix_element_end = matrix.element_end();
       i != matrix_element_end; ++i, ++j) {
    max_assign(*i, *j);
  }

  // The result is still closed.
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001175
*/
template <typename T>
void
Octagonal_Shape<T>::difference_assign(const Octagonal_Shape& y) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("difference_assign(y)", y);
  }

  Octagonal_Shape& x = *this;

  // Being lazy here is only harmful.
  // We close.
  x.strong_closure_assign();
  // The difference of an empty octagon and of an octagon `p' is empty.
  if (x.marked_empty()) {
    return;
  }
  // The difference of a octagon `p' and an empty octagon is `p'.
  if (y.marked_empty()) {
    return;
  }
  // If both octagons are zero-dimensional,
  // then at this point they are necessarily universe octagons,
  // so that their difference is empty.
  if (x.space_dim == 0) {
    x.set_empty();
    return;
  }

  if (y.contains(x)) {
    x.set_empty();
    return;
  }

  Octagonal_Shape new_oct(space_dim, EMPTY);
  // Difference is the union of strict complements of a defining basis of y.
  // An equivalent irredundant basis avoids reprocessing implied rows.
  const Constraint_System y_cs = y.minimized_constraints();
  for (const Constraint& c : std::as_const(y_cs)) {
    // Included rows have empty strict complements in x. Keeping their
    // relaxed boundary as a branch could weaken the abstraction.
    const auto relation = x.relation_with(c);
    if (relation.implies(Poly_Con_Relation::is_included())) {
      continue;
    }
    // One disjoint conjunct proves that all of x survives subtraction.
    if (relation.implies(Poly_Con_Relation::is_disjoint())) {
      return;
    }
    Octagonal_Shape z = x;
    const Linear_Expression e(c.expression());
    z.add_constraint(e <= 0);
    if (!z.is_empty()) {
      new_oct.upper_bound_assign(z);
      // Every branch is contained in x. Once their join is x, no later
      // complement can change the answer. Native equality is sufficient.
      if (new_oct.matrix == x.matrix) {
        return;
      }
    }
    if (c.is_equality()) {
      z = x;
      z.add_constraint(e >= 0);
      if (!z.is_empty()) {
        new_oct.upper_bound_assign(z);
        if (new_oct.matrix == x.matrix) {
          return;
        }
      }
    }
  }
  m_swap(new_oct);
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001176
*/
template <typename T>
bool
Octagonal_Shape<T>::simplify_using_context_assign(const Octagonal_Shape& y) {
  Octagonal_Shape& x = *this;
  const dimension_type dim = x.space_dimension();
  // Dimension-compatibility check.
  if (dim != y.space_dimension()) {
    throw_dimension_incompatible("simplify_using_context_assign(y)", y);
  }

  // Filter away the zero-dimensional case.
  if (dim == 0) {
    if (y.marked_empty()) {
      x.set_zero_dim_univ();
      return false;
    }
    else {
      return !x.marked_empty();
    }
  }

  // Filter away the case where `x' contains `y'
  // (this subsumes the case when `y' is empty).
  if (x.contains(y)) {
    // `y' is closed here; save the result before swapping in case x == y.
    const bool bool_result = !y.marked_empty();
    Octagonal_Shape<T> res(dim, UNIVERSE);
    x.m_swap(res);
    return bool_result;
  }

  // Filter away the case where `x' is empty.
  x.strong_closure_assign();
  if (x.marked_empty()) {
    // Search for a constraint of `y' that is not a tautology.
    // Check finite representability below before replacing x.
    dimension_type i;
    dimension_type j;
    // Prefer unary constraints.
    for (i = 0; i < (2*dim); i += 2) {
      if (!is_plus_infinity(y.matrix_at(i, i + 1))) {
        j = i + 1;
        goto found;
      }
      if (!is_plus_infinity(y.matrix_at(i + 1, i))) {
        j = i;
        ++i;
        goto found;
      }
    }
    // Unary entries were all infinite. Visit only the stored binary entries.
    for (i = 2; i < (2*dim); ++i) {
      const auto y_row = y.matrix[i];
      const dimension_type binary_end = i - (i % 2);
      for (j = 0; j < binary_end; ++j) {
        if (!is_plus_infinity(y_row[j])) {
          goto found;
        }
      }
    }

    // Not found: we were not able to build a constraint contradicting
    // one of the constraints in `y': `x' cannot be enlarged.
    return false;

  found:
    // Found: build a new OS contradicting the constraint found.
    PPL_ASSERT(i < 2*dim && j < 2*dim && i != j);
    PPL_DIRTY_TEMP(N, tmp);
    assign_r(tmp, 1, ROUND_UP);
    add_assign_r(tmp, tmp, y.matrix_at(i, j), ROUND_UP);
    // Retain the upward coefficient-width bound before exact negation.
    if constexpr (std::is_floating_point<T>::value) {
      tmp.raw_value() = Checked::materialize_native_value(tmp.raw_value());
    }
    // If a stricter opposite bound is not representable, keep x empty.
    if (is_plus_infinity(tmp)) {
      return false;
    }
    // Round down to preserve the strict contradiction.
    neg_assign_r(tmp, tmp, ROUND_DOWN);
    // Unsigned numeric types may not represent the opposite bound.
    if (is_minus_infinity(tmp)) {
      return false;
    }
    Octagonal_Shape<T> res(dim, UNIVERSE);
    swap(res.matrix_at(j, i), tmp);
    x.m_swap(res);
    return false;
  }

  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded
                || std::numeric_limits<coefficient_type_base>::is_integer) {
    const bool box = native_box_certificate() && y.native_box_certificate();
    if (box || (!native_affine_certificate()
                && !native_exact_closure_certificate())) {
      return rounded_simplify_using_context_assign(y, box);
    }
  }

  // Here `x' and `y' are not empty and strongly closed;
  // also, `x' does not contain `y'.
  // Let `target' be the intersection of `x' and `y'.
  Octagonal_Shape<T> target = x;
  target.intersection_assign(y);
  const bool bool_result = !target.is_empty();

  // Compute redundancy information for x and ...
  Implementation::Octagonal_Shapes::Packed_Redundancy x_non_redundant;
  x.non_redundant_matrix_entries(x_non_redundant);
  // ... count the non-redundant constraints.
  dimension_type x_num_non_redundant = 0;
  for (size_t i = x_non_redundant.size(); i-- > 0 ; ) {
    x_num_non_redundant += x_non_redundant[i].count_ones();
  }
  PPL_ASSERT(x_num_non_redundant > 0);

  // Let `yy' be a copy of `y': we will keep adding to `yy'
  // the non-redundant constraints of `x',
  // stopping as soon as `yy' becomes equal to `target'.
  Octagonal_Shape<T> yy = y;

  // The constraints added to `yy' will be recorded in `res' ...
  Octagonal_Shape<T> res(dim, UNIVERSE);
  // ... and we will count them too.
  dimension_type res_num_non_redundant = 0;

  // Compute leader information for `x'.
  std::vector<dimension_type> x_leaders;
  x.compute_leaders(x_leaders);
  bool singleton_classes = true;
  for (dimension_type i = 0; i < (2*dim); ++i) {
    if (x_leaders[i] != i) {
      singleton_classes = false;
      break;
    }
  }

  // First go through the unary equality constraints.
  // Find the leader of the singular equivalence class (it is even!).
  dimension_type sing_leader;
  for (sing_leader = 0; sing_leader < (2*dim); sing_leader += 2) {
    if (sing_leader == x_leaders[sing_leader]) {
      const N& x_s_ss = x.matrix_at(sing_leader, sing_leader + 1);
      const N& x_ss_s = x.matrix_at(sing_leader + 1, sing_leader);
      if (is_additive_inverse(x_s_ss, x_ss_s)) {
        // Singular leader found.
        break;
      }
    }
  }

  // Unary equalities have `sing_leader' as a leader.
  for (dimension_type i = sing_leader; i < (2*dim); i += 2) {
    if (x_leaders[i] != sing_leader) {
      continue;
    }
    // Found a unary equality constraint:
    // see if any of the two inequalities have to be added.
    const N& x_i_ii = x.matrix_at(i, i + 1);
    N& yy_i_ii = yy.matrix_at(i, i + 1);
    if (x_i_ii < yy_i_ii) {
      // The \leq inequality is not implied by context.
      res.matrix_at(i, i + 1) = x_i_ii;
      ++res_num_non_redundant;
      // Tighten context `yy' using the newly added constraint.
      yy_i_ii = x_i_ii;
      yy.reset_strongly_closed();
    }
    const N& x_ii_i = x.matrix_at(i + 1, i);
    N& yy_ii_i = yy.matrix_at(i + 1, i);
    if (x_ii_i < yy_ii_i) {
      // The \geq inequality is not implied by context.
      res.matrix_at(i + 1, i) = x_ii_i;
      ++res_num_non_redundant;
      // Tighten context `yy' using the newly added constraint.
      yy_ii_i = x_ii_i;
      yy.reset_strongly_closed();
    }
    // Restore strong closure, if it was lost.
    if (!yy.marked_strongly_closed()) {
      Variable var_i(i/2);
      yy.incremental_strong_closure_assign(var_i);
      if (target.contains(yy)) {
        // Target reached: swap `x' and `res' if needed.
        if (res_num_non_redundant < x_num_non_redundant) {
          res.reset_strongly_closed();
          x.m_swap(res);
        }
        return bool_result;
      }
    }
  }

  // Go through the binary equality constraints.
  for (dimension_type i = 0; i < (2*dim); ++i) {
    const dimension_type j = x_leaders[i];
    if ((j == i) || (j == sing_leader)) {
      continue;
    }
    const N& x_i_j = x.matrix_at(i, j);
    PPL_ASSERT(!is_plus_infinity(x_i_j));
    N& yy_i_j = yy.matrix_at(i, j);
    if (x_i_j < yy_i_j) {
      res.matrix_at(i, j) = x_i_j;
      ++res_num_non_redundant;
      // Tighten context `yy' using the newly added constraint.
      yy_i_j = x_i_j;
      yy.reset_strongly_closed();
    }
    const N& x_j_i = x.matrix_at(j, i);
    N& yy_j_i = yy.matrix_at(j, i);
    PPL_ASSERT(!is_plus_infinity(x_j_i));
    if (x_j_i < yy_j_i) {
      res.matrix_at(j, i) = x_j_i;
      ++res_num_non_redundant;
      // Tighten context `yy' using the newly added constraint.
      yy_j_i = x_j_i;
      yy.reset_strongly_closed();
    }
    // Restore strong closure, if it was lost.
    if (!yy.marked_strongly_closed()) {
      Variable var_j(j/2);
      yy.incremental_strong_closure_assign(var_j);
      if (target.contains(yy)) {
        // Target reached: swap `x' and `res' if needed.
        if (res_num_non_redundant < x_num_non_redundant) {
          res.reset_strongly_closed();
          x.m_swap(res);
        }
        return bool_result;
      }
    }
  }

  // Finally go through the (proper) inequality constraints:
  // both indices i and j should be leaders.
  using namespace Implementation::Octagonal_Shapes;
  for (dimension_type i = 0; i < (2*dim); ++i) {
    if (i != x_leaders[i]) {
      continue;
    }
    const auto x_non_redundant_i = x_non_redundant[i];
    const dimension_type row_size = OR_Matrix<N>::row_size(i);
    const dimension_type ci = coherent_index(i);
    // With singleton classes, lower-variable entries are later coherent
    // mirrors. Retain unary bounds and each pair's first occurrence.
    const dimension_type first_j = singleton_classes ? i - (i % 2) : 0;
    for (dimension_type j = first_j; j < (2*dim); ++j) {
      if (j != x_leaders[j]) {
        continue;
      }
      // Match the coherent storage lookup used by matrix_at().
      if (j < row_size) {
        if (!x_non_redundant_i[j]) {
          continue;
        }
      }
      else if (!x_non_redundant[coherent_index(j)][ci]) {
        continue;
      }
      else {
        // The coherently stored constraint is nonredundant; compare its bounds below.
      }
      N& yy_i_j = yy.matrix_at(i, j);
      const N& x_i_j = x.matrix_at(i, j);
      if (x_i_j < yy_i_j) {
        res.matrix_at(i, j) = x_i_j;
        ++res_num_non_redundant;
        // Tighten context `yy' using the newly added constraint.
        yy_i_j = x_i_j;
        yy.reset_strongly_closed();
        Variable var(i/2);
        yy.incremental_strong_closure_assign(var);
        if (target.contains(yy)) {
          // Target reached: swap `x' and `res' if needed.
          if (res_num_non_redundant < x_num_non_redundant) {
            res.reset_strongly_closed();
            x.m_swap(res);
          }
          return bool_result;
        }
      }
    }
  }
  // All bounds of a complete original-X basis have been considered.
  // The incrementally closed YY can miss the sufficient containment test
  // (incremental_strong_closure_assign() is not complete when the updated
  // variable is related to two or more other variables), but YY and target
  // now represent the same intersection: every skipped bound of X was
  // implied by a valid bound of YY.
  if (res_num_non_redundant < x_num_non_redundant) {
    res.reset_strongly_closed();
    x.m_swap(res);
  }
  return bool_result;
}

template <typename T>
void
Octagonal_Shape<T>::add_space_dimensions_and_embed(dimension_type m) {
  check_space_dimension_overflow(m, max_space_dimension() - space_dim,
                                 "PPL::Octagonal_Shape::",
                                 "add_space_dimensions_and_embed(m)",
                                 "adding m new space dimensions exceeds "
                                 "the maximum allowed space dimension");
  // Adding no dimensions is a no-op.
  if (m == 0) {
    return;
  }

  const dimension_type new_dim = space_dim + m;
  const bool was_zero_dim_univ = !marked_empty() && space_dim == 0;

  // To embed an n-dimension space octagon in a (n + m)-dimension space,
  // we just add `m' variables in the matrix of constraints.
  matrix.grow(new_dim);
  space_dim = new_dim;
  // If `*this' was the zero-dim space universe octagon,
  // then we can set the strongly closure flag.
  if (was_zero_dim_univ) {
    set_strongly_closed();
  }

  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::add_space_dimensions_and_project(dimension_type m) {
  check_space_dimension_overflow(m, max_space_dimension() - space_dim,
                                 "PPL::Octagonal_Shape::",
                                 "add_space_dimensions_and_project(m)",
                                 "adding m new space dimensions exceeds "
                                 "the maximum allowed space dimension");
  // Adding no dimensions is a no-op.
  if (m == 0) {
    return;
  }

  const dimension_type n = matrix.num_rows();

  // To project an n-dimension space OS in a (space_dim + m)-dimension space,
  // we just add `m' columns and rows in the matrix of constraints.
  add_space_dimensions_and_embed(m);
  // We insert 0 where it needs.
  // Attention: now num_rows of matrix is update!
  for (auto i = matrix.row_begin() + n,
         matrix_row_end =  matrix.row_end(); i != matrix_row_end; i += 2) {
    typename OR_Matrix<N>::row_reference_type x_i = *i;
    typename OR_Matrix<N>::row_reference_type x_ci = *(i + 1);
    const dimension_type ind = i.index();
    assign_r(x_i[ind + 1], 0, ROUND_NOT_NEEDED);
    assign_r(x_ci[ind], 0, ROUND_NOT_NEEDED);
  }

  if (marked_strongly_closed()) {
    reset_strongly_closed();
  }
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::remove_space_dimensions(const Variables_Set& vars) {
  // The removal of no dimensions from any octagon is a no-op.
  // Note that this case also captures the only legal removal of
  // dimensions from a octagon in a 0-dim space.
  if (vars.empty()) {
    PPL_ASSERT(OK());
    return;
  }

  // Dimension-compatibility check.
  const dimension_type min_space_dim = vars.space_dimension();
  if (space_dim < min_space_dim) {
    throw_dimension_incompatible("remove_space_dimensions(vs)", min_space_dim);
  }

  const dimension_type new_space_dim = space_dim - vars.size();

  strong_closure_assign();
  // When removing _all_ dimensions from an octagon,
  // we obtain the zero-dimensional octagon.
  if (new_space_dim == 0) {
    matrix.shrink(0);
    if (!marked_empty()) {
      // We set the zero_dim_univ flag.
      set_zero_dim_univ();
    }
    space_dim = 0;
    PPL_ASSERT(OK());
    return;
  }

  // We consider each variable and we check if it has to be removed.
  // If it has to be removed, we pass to the next one, then we will
  // overwrite its representation in the matrix.
  typedef typename OR_Matrix<N>::element_iterator Elem_Iter;
  typedef typename std::iterator_traits<Elem_Iter>::difference_type diff_t;

  dimension_type first = *vars.begin();
  const dimension_type first_size = 2 * first * (first + 1);
  Elem_Iter iter = matrix.element_begin() + static_cast<diff_t>(first_size);

  for (dimension_type i = first + 1; i < space_dim; ++i) {
    if (vars.count(i) == 0) {
      typename OR_Matrix<N>::row_iterator row_iter = matrix.row_begin() + 2*i;
      typename OR_Matrix<N>::row_reference_type row_ref = *row_iter;
      typename OR_Matrix<N>::row_reference_type row_ref1 = *(++row_iter);
      // Beware: first we shift the cells corresponding to the first
      // row of variable(j), then we shift the cells corresponding to the
      // second row. We recall that every variable is represented
      // in the `matrix' by two rows and two columns.
      for (dimension_type j = 0; j <= i; ++j) {
        if (vars.count(j) == 0) {
          assign_or_swap(*(iter++), row_ref[2*j]);
          assign_or_swap(*(iter++), row_ref[(2*j) + 1]);
        }
      }
      for (dimension_type j = 0; j <= i; ++j) {
        if (vars.count(j) == 0) {
          assign_or_swap(*(iter++), row_ref1[2*j]);
          assign_or_swap(*(iter++), row_ref1[(2*j) + 1]);
        }
      }
    }
  }
  // Update the space dimension.
  matrix.shrink(new_space_dim);
  space_dim = new_space_dim;
  PPL_ASSERT(OK());
}

template <typename T>
template <typename Partial_Function>
void
Octagonal_Shape<T>::map_space_dimensions(const Partial_Function& pfunc) {
  if (space_dim == 0) {
    return;
  }

  if (pfunc.has_empty_codomain()) {
    // All dimensions vanish: the octagon becomes zero_dimensional.
    remove_higher_space_dimensions(0);
    return;
  }

  const dimension_type new_space_dim = pfunc.max_in_codomain() + 1;
  // If we are going to actually reduce the space dimension,
  // then shortest-path closure is required to keep precision.
  if (new_space_dim < space_dim) {
    strong_closure_assign();
  }
  // If the octagon is empty, then it is sufficient to adjust
  // the space dimension of the octagon.
  if (marked_empty()) {
    remove_higher_space_dimensions(new_space_dim);
    return;
  }

  if constexpr (std::is_same_v<T, mpq_class>) {
    if (new_space_dim == space_dim) {
      bool identity = true;
      for (dimension_type i = 0; i < space_dim; ++i) {
        dimension_type mapped;
        if (!pfunc.maps(i, mapped) || mapped != i) {
          identity = false;
          break;
        }
      }
      if (identity) {
        return;
      }
    }
  }

  // We create a new matrix with the new space dimension.
  OR_Matrix<N> x(new_space_dim);

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;

  row_iterator m_begin = x.row_begin();

  for (auto i_iter = matrix.row_begin(), i_end = matrix.row_end();
       i_iter != i_end; i_iter += 2) {
    dimension_type new_i;
    dimension_type i = i_iter.index()/2;
    // We copy and place in the position into `x' the only cells of
    // the `matrix' that refer to both mapped variables,
    // the variable `i' and `j'.
    if (pfunc.maps(i, new_i)) {
      row_reference r_i = *i_iter;
      row_reference r_ii = *(i_iter + 1);
      dimension_type double_new_i = 2*new_i;
      row_iterator x_iter = m_begin + double_new_i;
      row_reference x_i = *x_iter;
      row_reference x_ii = *(x_iter + 1);
      for (dimension_type j = 0; j <= i; ++j) {
        dimension_type new_j;
        // If also the second variable is mapped, we work.
        if (pfunc.maps(j, new_j)) {
          dimension_type dj = 2*j;
          dimension_type double_new_j = 2*new_j;
          // Mapped the constraints, exchanging the indexes.
          // Attention: our matrix is pseudo-triangular.
          // If new_j > new_i, we must consider, as rows, the rows of
          // the variable new_j, and not of new_i ones.
          if (new_i >= new_j) {
            assign_or_swap(x_i[double_new_j], r_i[dj]);
            assign_or_swap(x_ii[double_new_j], r_ii[dj]);
            assign_or_swap(x_ii[double_new_j + 1], r_ii[dj + 1]);
            assign_or_swap(x_i[double_new_j + 1], r_i[dj + 1]);
          }
          else {
            row_iterator x_j_iter = m_begin + double_new_j;
            row_reference x_j = *x_j_iter;
            row_reference x_jj = *(x_j_iter + 1);
            assign_or_swap(x_jj[double_new_i + 1], r_i[dj]);
            assign_or_swap(x_jj[double_new_i], r_ii[dj]);
            assign_or_swap(x_j[double_new_i + 1], r_i[dj + 1]);
            assign_or_swap(x_j[double_new_i], r_ii[dj + 1]);
          }

        }
      }
    }
  }

  using std::swap;
  swap(matrix, x);
  space_dim = new_space_dim;
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001171
*/
template <typename T>
void
Octagonal_Shape<T>::intersection_assign(const Octagonal_Shape& y) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("intersection_assign(y)", y);
  }

  // If one of the two octagons is empty, the intersection is empty.
  if (marked_empty()) {
    return;
  }
  if (y.marked_empty()) {
    set_empty();
    return;
  }
  // If both octagons are zero-dimensional,then at this point
  // they are necessarily non-empty,
  // so that their intersection is non-empty too.
  if (space_dim == 0) {
    return;
  }
  // To intersect two octagons we compare the constraints
  // and we choose the less values.
  bool changed = false;

  typename OR_Matrix<N>::const_element_iterator j = y.matrix.element_begin();
  for (auto i = matrix.element_begin(),
         matrix_element_end = matrix.element_end();
       i != matrix_element_end;
       ++i, ++j) {
    N& elem = *i;
    const N& y_elem = *j;
    if (y_elem < elem) {
      elem = y_elem;
      changed = true;
    }
  }

  // This method not preserve the closure.
  if (changed && marked_strongly_closed()) {
    reset_strongly_closed();
  }
  PPL_ASSERT(OK());
}

template <typename T>
template <typename Iterator>
void
Octagonal_Shape<T>::CC76_extrapolation_assign(const Octagonal_Shape& y,
                                              Iterator first, Iterator last,
                                              unsigned* tp) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("CC76_extrapolation_assign(y)", y);
  }

  // Assume `y' is contained in or equal to `*this'.
  PPL_EXPECT_HEAVY(copy_contains(*this, y));

  // If both octagons are zero-dimensional,
  // since `*this' contains `y', we simply return `*this'.
  if (space_dim == 0) {
    return;
  }

  strong_closure_assign();
  // If `*this' is empty, since `*this' contains `y', `y' is empty too.
  if (marked_empty()) {
    return;
  }
  y.strong_closure_assign();
  // If `y' is empty, we return.
  if (y.marked_empty()) {
    return;
  }

  // If there are tokens available, work on a temporary copy.
  if ((tp != nullptr) && (*tp > 0)) {
    Octagonal_Shape x_tmp(*this);
    x_tmp.CC76_extrapolation_assign(y, first, last, nullptr);
    // If the widening was not precise, use one of the available tokens.
    if (!contains(x_tmp)) {
      --(*tp);
    }
    return;
  }

  // Compare each constraint in `y' to the corresponding one in `*this'.
  // The constraint in `*this' is kept as is if it is stronger than or
  // equal to the constraint in `y'; otherwise, the inhomogeneous term
  // of the constraint in `*this' is further compared with elements taken
  // from a sorted container (the stop-points, provided by the user), and
  // is replaced by the first entry, if any, which is greater than or equal
  // to the inhomogeneous term. If no such entry exists, the constraint
  // is removed altogether.
  typename OR_Matrix<N>::const_element_iterator j = y.matrix.element_begin();
  for (auto i = matrix.element_begin(),
         matrix_element_end = matrix.element_end();
       i != matrix_element_end;
       ++i, ++j) {
    const N& y_elem = *j;
    N& elem = *i;
    if (y_elem < elem) {
      Iterator k = std::lower_bound(first, last, elem);
      if (k != last) {
        if (elem < *k) {
          assign_r(elem, *k, ROUND_UP);
        }
      }
      else {
        assign_r(elem, PLUS_INFINITY, ROUND_NOT_NEEDED);
      }
    }
  }

  reset_strongly_closed();
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>
::get_limiting_octagon(const Constraint_System& cs,
                       Octagonal_Shape& limiting_octagon) const {
  const dimension_type cs_space_dim = cs.space_dimension();
  // Private method: the caller has to ensure the following.
  PPL_ASSERT(cs_space_dim <= space_dim);

  strong_closure_assign();
  bool is_oct_changed = false;

  // Allocate temporaries outside of the loop.
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);
  PPL_DIRTY_TEMP_COEFFICIENT(term);
  PPL_DIRTY_TEMP(N, d);

  for (const Constraint& c : std::as_const(cs)) {
    dimension_type num_vars = 0;
    dimension_type i = 0;
    dimension_type j = 0;
    // Constraints that are not octagonal differences are ignored.
    if (!Octagonal_Shape_Helper
      ::extract_octagonal_difference(c, cs_space_dim, num_vars, i, j,
                                     coeff, term) || (num_vars == 0)) {
      continue;
    }

    typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
    typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;
    typedef typename OR_Matrix<N>::row_iterator row_iterator;
    typedef typename OR_Matrix<N>::row_reference_type row_reference;
    Row_iterator m_begin = matrix.row_begin();
    // Select the cell to be modified for the "<=" part of the constraint.
    Row_iterator i_iter = m_begin + i;
    Row_reference m_i = *i_iter;
    OR_Matrix<N>& lo_mat = limiting_octagon.matrix;
    row_iterator lo_iter = lo_mat.row_begin() + i;
    row_reference lo_m_i = *lo_iter;
    N& lo_m_i_j = lo_m_i[j];
    if (coeff < 0) {
      neg_assign(coeff);
    }
    // Compute the bound for `m_i_j', rounding towards plus infinity.
    div_round_up(d, term, coeff);
    if (m_i[j] <= d) {
      if (c.is_inequality()) {
        if (lo_m_i_j > d) {
          lo_m_i_j = d;
          is_oct_changed = true;
        }
      }
    }
  }
  // In general, adding a constraint does not preserve the strongly
  // closure of the octagon.
  if (is_oct_changed && limiting_octagon.marked_strongly_closed()) {
    limiting_octagon.reset_strongly_closed();
  }
}

template <typename T>
void
Octagonal_Shape<T>
::limited_CC76_extrapolation_assign(const Octagonal_Shape& y,
                                    const Constraint_System& cs,
                                    unsigned* tp) {

  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("limited_CC76_extrapolation_assign(y, cs)",
                                 y);
  }
  // `cs' must be dimension-compatible with the two octagons.
  const dimension_type cs_space_dim = cs.space_dimension();
  if (space_dim < cs_space_dim) {
    throw_constraint_incompatible("limited_CC76_extrapolation_assign(y, cs)");
  }

  // Strict inequalities not allowed.
  if (cs.has_strict_inequalities()) {
    throw_constraint_incompatible("limited_CC76_extrapolation_assign(y, cs)");
  }

  // The limited CC76-extrapolation between two octagons in a
  // zero-dimensional space is a octagon in a zero-dimensional
  // space, too.
  if (space_dim == 0) {
    return;
  }

  // Assume `y' is contained in or equal to `*this'.
  PPL_EXPECT_HEAVY(copy_contains(*this, y));

  // If `*this' is empty, since `*this' contains `y', `y' is empty too.
  if (marked_empty()) {
    return;
  }

  // If `y' is empty, we return.
  if (y.marked_empty()) {
    return;
  }

  Octagonal_Shape limiting_octagon(space_dim, UNIVERSE);
  get_limiting_octagon(cs, limiting_octagon);
  CC76_extrapolation_assign(y, tp);
  intersection_assign(limiting_octagon);
}

template <typename T>
void
Octagonal_Shape<T>::BHMZ05_widening_assign(const Octagonal_Shape& y,
                                           unsigned* tp) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("BHMZ05_widening_assign(y)", y);
  }

  // Assume `y' is contained in or equal to `*this'.
  PPL_EXPECT_HEAVY(copy_contains(*this, y));

  // Compute the affine dimension of `y'.
  const dimension_type y_affine_dim = y.affine_dimension();
  // If the affine dimension of `y' is zero, then either `y' is
  // zero-dimensional, or it is empty, or it is a singleton.
  // In all cases, due to the inclusion hypothesis, the result is `*this'.
  if (y_affine_dim == 0) {
    return;
  }

  // If the affine dimension has changed, due to the inclusion hypothesis,
  // the result is `*this'.
  const dimension_type x_affine_dim = affine_dimension();
  PPL_ASSERT(x_affine_dim >= y_affine_dim);
  if (x_affine_dim != y_affine_dim) {
    return;
  }
  // If there are tokens available, work on a temporary copy.
  if ((tp != nullptr) && (*tp > 0)) {
    Octagonal_Shape x_tmp(*this);
    x_tmp.BHMZ05_widening_assign(y, nullptr);
    // If the widening was not precise, use one of the available tokens.
    if (!contains(x_tmp)) {
      --(*tp);
    }
    return;
  }

  // Here no token is available.
  PPL_ASSERT(marked_strongly_closed() && y.marked_strongly_closed());
  // Minimize `y'.
  y.strong_reduction_assign();

  // Extrapolate unstable bounds.
  typename OR_Matrix<N>::const_element_iterator j = y.matrix.element_begin();
  for (auto i = matrix.element_begin(),
       matrix_element_end = matrix.element_end();
       i != matrix_element_end;
       ++i, ++j) {
    N& elem = *i;
      // Note: in the following line the use of `!=' (as opposed to
      // the use of `<' that would seem -but is not- equivalent) is
      // intentional.
    if (*j != elem) {
      assign_r(elem, PLUS_INFINITY, ROUND_NOT_NEEDED);
    }
  }
  reset_strongly_closed();
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>
::limited_BHMZ05_extrapolation_assign(const Octagonal_Shape& y,
                                      const Constraint_System& cs,
                                      unsigned* tp) {

  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("limited_BHMZ05_extrapolation_assign(y, cs)",
                                 y);
  }

  // `cs' must be dimension-compatible with the two octagons.
  const dimension_type cs_space_dim = cs.space_dimension();
  if (space_dim < cs_space_dim) {
    throw_constraint_incompatible("limited_CH78_extrapolation_assign(y, cs)");
  }

  // Strict inequalities not allowed.
  if (cs.has_strict_inequalities()) {
    throw_constraint_incompatible("limited_CH78_extrapolation_assign(y, cs)");
  }

  // The limited BHMZ05-extrapolation between two octagons in a
  // zero-dimensional space is a octagon in a zero-dimensional
  // space, too.
  if (space_dim == 0) {
    return;
  }

  // Assume `y' is contained in or equal to `*this'.
  PPL_EXPECT_HEAVY(copy_contains(*this, y));

  // If `*this' is empty, since `*this' contains `y', `y' is empty too.
  if (marked_empty()) {
    return;
  }
  // If `y' is empty, we return.
  if (y.marked_empty()) {
    return;
  }

  Octagonal_Shape limiting_octagon(space_dim, UNIVERSE);
  get_limiting_octagon(cs, limiting_octagon);
  BHMZ05_widening_assign(y, tp);
  intersection_assign(limiting_octagon);
}

template <typename T>
void
Octagonal_Shape<T>::CC76_narrowing_assign(const Octagonal_Shape& y) {
  // Dimension-compatibility check.
  if (space_dim != y.space_dim) {
    throw_dimension_incompatible("CC76_narrowing_assign(y)", y);
  }
  if (this == &y) {
    return;
  }

  // Assume `*this' is contained in or equal to `y'.
  PPL_EXPECT_HEAVY(copy_contains(y, *this));

  // If both octagons are zero-dimensional, since `*this' contains `y',
  // we simply return '*this'.
  if (space_dim == 0) {
    return;
  }

  y.strong_closure_assign();
  // If `y' is empty, since `y' contains `*this', `*this' is empty too.
  if (y.marked_empty()) {
    return;
  }

  strong_closure_assign();
  // If `*this' is empty, we return.
  if (marked_empty()) {
    return;
  }

  // Retain all finite bounds of y and the bounds of x in its other
  // directions. The precondition ensures that x satisfies all of them.
  // In a rounded closure x can still store infinity in a direction that
  // y bounds, so skipping such cells could lose an original bound of y.
  bool is_oct_changed = false;
  typename OR_Matrix<N>::const_element_iterator j = y.matrix.element_begin();
  for (auto i = matrix.element_begin(),
         matrix_element_end = matrix.element_end();
       i != matrix_element_end;
       ++i, ++j) {
    if (!is_plus_infinity(*j) && *i != *j) {
      *i = *j;
      is_oct_changed = true;
    }
  }

  if (is_oct_changed && marked_strongly_closed()) {
    reset_strongly_closed();
  }
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>
::deduce_v_pm_u_bounds(const dimension_type v_id,
                       const dimension_type last_id,
                       const Linear_Expression& sc_expr,
                       Coefficient_traits::const_reference sc_denom,
                       const N& ub_v) {
  // Private method: the caller has to ensure the following.
  PPL_ASSERT(sc_denom > 0);
  PPL_ASSERT(!is_plus_infinity(ub_v));

  PPL_DIRTY_TEMP(mpq_class, mpq_sc_denom);
  assign_r(mpq_sc_denom, sc_denom, ROUND_NOT_NEEDED);

  // No need to consider indices greater than `last_id'.
  const dimension_type n_v = 2*v_id;
  typename OR_Matrix<N>::row_reference_type m_cv = matrix[n_v + 1];

  // Speculatively allocate temporaries out of the loop.
  PPL_DIRTY_TEMP(N, half);
  PPL_DIRTY_TEMP(mpq_class, minus_lb_u);
  PPL_DIRTY_TEMP(mpq_class, q);
  PPL_DIRTY_TEMP(mpq_class, minus_q);
  PPL_DIRTY_TEMP(mpq_class, ub_u);
  PPL_DIRTY_TEMP(mpq_class, lb_u);
  PPL_DIRTY_TEMP(N, up_approx);
  PPL_DIRTY_TEMP_COEFFICIENT(minus_expr_u);

  for (auto u = sc_expr.begin(),
      u_end = sc_expr.lower_bound(Variable(last_id + 1)); u != u_end; ++u) {
    const dimension_type u_id = u.variable().id();
    // Skip the case when `u_id == v_id'.
    if (u_id == v_id) {
      continue;
    }
    const Coefficient& expr_u = *u;

    const dimension_type n_u = u_id*2;
    // If `expr_u' is positive, we can improve `v - u'.
    if (expr_u > 0) {
      if (expr_u >= sc_denom) {
        // Here q >= 1: deducing `v - u <= ub_v - ub_u'.
        // We avoid to check if `ub_u' is plus infinity, because
        // it is used for the computation of `ub_v'.
        // Let half = m_cu_u / 2.
        div_2exp_assign_r(half, matrix[n_u + 1][n_u], 1, ROUND_UP);
        N& m_v_minus_u = (n_v < n_u) ? matrix[n_u][n_v] : m_cv[n_u + 1];
        sub_assign_r(m_v_minus_u, ub_v, half, ROUND_UP);
      }
      else {
        // Here 0 < q < 1.
        typename OR_Matrix<N>::row_reference_type m_u = matrix[n_u];
        const N& m_u_cu = m_u[n_u + 1];
        if (!is_plus_infinity(m_u_cu)) {
          // Let `ub_u' and `lb_u' be the known upper and lower bound
          // for `u', respectively. The upper bound for `v - u' is
          // computed as `ub_v - (q * ub_u + (1-q) * lb_u)',
          // i.e., `ub_v + (-lb_u) - q * (ub_u + (-lb_u))'.
          assign_r(minus_lb_u, m_u_cu, ROUND_NOT_NEEDED);
          div_2exp_assign_r(minus_lb_u, minus_lb_u, 1, ROUND_NOT_NEEDED);
          assign_r(q, expr_u, ROUND_NOT_NEEDED);
          div_assign_r(q, q, mpq_sc_denom, ROUND_NOT_NEEDED);
          assign_r(ub_u, matrix[n_u + 1][n_u], ROUND_NOT_NEEDED);
          div_2exp_assign_r(ub_u, ub_u, 1, ROUND_NOT_NEEDED);
          // Compute `ub_u - lb_u'.
          add_assign_r(ub_u, ub_u, minus_lb_u, ROUND_NOT_NEEDED);
          // Compute `(-lb_u) - q * (ub_u - lb_u)'.
          sub_mul_assign_r(minus_lb_u, q, ub_u, ROUND_NOT_NEEDED);
          assign_r(up_approx, minus_lb_u, ROUND_UP);
          // Deducing `v - u <= ub_v - (q * ub_u + (1-q) * lb_u)'.
          N& m_v_minus_u = (n_v < n_u) ? m_u[n_v] : m_cv[n_u + 1];
          add_assign_r(m_v_minus_u, ub_v, up_approx, ROUND_UP);
        }
      }
    }
    else {
      PPL_ASSERT(expr_u < 0);
      // If `expr_u' is negative, we can improve `v + u'.
      neg_assign(minus_expr_u, expr_u);
      if (minus_expr_u >= sc_denom) {
        // Here q <= -1: Deducing `v + u <= ub_v + lb_u'.
        // We avoid to check if `lb_u' is plus infinity, because
        // it is used for the computation of `ub_v'.
        // Let half = m_u_cu / 2.
        div_2exp_assign_r(half, matrix[n_u][n_u + 1], 1, ROUND_UP);
        N& m_v_plus_u = (n_v < n_u) ? matrix[n_u + 1][n_v] : m_cv[n_u];
        sub_assign_r(m_v_plus_u, ub_v, half, ROUND_UP);
      }
      else {
        // Here -1 < q < 0.
        typename OR_Matrix<N>::row_reference_type m_cu = matrix[n_u + 1];
        const N& m_cu_u = m_cu[n_u];
        if (!is_plus_infinity(m_cu_u)) {
          // Let `ub_u' and `lb_u' be the known upper and lower bound
          // for `u', respectively. The upper bound for `v + u' is
          // computed as `ub_v + ((-q) * lb_u + (1 + q) * ub_u)',
          // i.e., `ub_v + ub_u + (-q) * (lb_u - ub_u)'.
          assign_r(ub_u, m_cu[n_u], ROUND_NOT_NEEDED);
          div_2exp_assign_r(ub_u, ub_u, 1, ROUND_NOT_NEEDED);
          assign_r(minus_q, minus_expr_u, ROUND_NOT_NEEDED);
          div_assign_r(minus_q, minus_q, mpq_sc_denom, ROUND_NOT_NEEDED);
          assign_r(lb_u, matrix[n_u][n_u + 1], ROUND_NOT_NEEDED);
          div_2exp_assign_r(lb_u, lb_u, 1, ROUND_NOT_NEEDED);
          neg_assign_r(lb_u, lb_u, ROUND_NOT_NEEDED);
          // Compute `lb_u - ub_u'.
          sub_assign_r(lb_u, lb_u, ub_u, ROUND_NOT_NEEDED);
          // Compute `ub_u + (-q) * (lb_u - ub_u)'.
          add_mul_assign_r(ub_u, minus_q, lb_u, ROUND_NOT_NEEDED);
          assign_r(up_approx, ub_u, ROUND_UP);
          // Deducing `v + u <= ub_v + ((-q) * lb_u + (1 + q) * ub_u)'.
          N& m_v_plus_u = (n_v < n_u) ? m_cu[n_v] : m_cv[n_u];
          add_assign_r(m_v_plus_u, ub_v, up_approx, ROUND_UP);
        }
      }
    }
  }
}

template <typename T>
void
Octagonal_Shape<T>
::deduce_minus_v_pm_u_bounds(const dimension_type v_id,
                             const dimension_type last_id,
                             const Linear_Expression& sc_expr,
                             Coefficient_traits::const_reference sc_denom,
                             const N& minus_lb_v) {
  // Private method: the caller has to ensure the following.
  PPL_ASSERT(sc_denom > 0);
  PPL_ASSERT(!is_plus_infinity(minus_lb_v));

  PPL_DIRTY_TEMP(mpq_class, mpq_sc_denom);
  assign_r(mpq_sc_denom, sc_denom, ROUND_NOT_NEEDED);

  // No need to consider indices greater than `last_id'.
  const dimension_type n_v = 2*v_id;
  typename OR_Matrix<N>::row_reference_type m_v = matrix[n_v];

  // Speculatively allocate temporaries out of the loop.
  PPL_DIRTY_TEMP(N, half);
  PPL_DIRTY_TEMP(mpq_class, ub_u);
  PPL_DIRTY_TEMP(mpq_class, q);
  PPL_DIRTY_TEMP(mpq_class, minus_lb_u);
  PPL_DIRTY_TEMP(N, up_approx);
  PPL_DIRTY_TEMP_COEFFICIENT(minus_expr_u);

  for (auto u = sc_expr.begin(),
      u_end = sc_expr.lower_bound(Variable(last_id + 1)); u != u_end; ++u) {
    const dimension_type u_id = u.variable().id();
    // Skip the case when `u_id == v_id'.
    if (u_id == v_id) {
      continue;
    }
    const Coefficient& expr_u = *u;

    const dimension_type n_u = u_id*2;
    // If `expr_u' is positive, we can improve `-v + u'.
    if (expr_u > 0) {
      if (expr_u >= sc_denom) {
        // Here q >= 1: deducing `-v + u <= lb_u - lb_v',
        // i.e., `u - v <= (-lb_v) - (-lb_u)'.
        // We avoid to check if `lb_u' is plus infinity, because
        // it is used for the computation of `lb_v'.
        // Let half = m_u_cu / 2.
        div_2exp_assign_r(half, matrix[n_u][n_u + 1], 1, ROUND_UP);
        N& m_u_minus_v = (n_v < n_u) ? matrix[n_u + 1][n_v + 1] : m_v[n_u];
        sub_assign_r(m_u_minus_v, minus_lb_v, half, ROUND_UP);
      }
      else {
        // Here 0 < q < 1.
        typename OR_Matrix<N>::row_reference_type m_cu = matrix[n_u + 1];
        const N& m_cu_u = m_cu[n_u];
        if (!is_plus_infinity(m_cu_u)) {
          // Let `ub_u' and `lb_u' be the known upper and lower bound
          // for `u', respectively. The upper bound for `u - v' is
          // computed as `(q * lb_u + (1-q) * ub_u) - lb_v',
          // i.e., `ub_u - q * (ub_u + (-lb_u)) + minus_lb_v'.
          assign_r(ub_u, m_cu[n_u], ROUND_NOT_NEEDED);
          div_2exp_assign_r(ub_u, ub_u, 1, ROUND_NOT_NEEDED);
          assign_r(q, expr_u, ROUND_NOT_NEEDED);
          div_assign_r(q, q, mpq_sc_denom, ROUND_NOT_NEEDED);
          assign_r(minus_lb_u, matrix[n_u][n_u + 1], ROUND_NOT_NEEDED);
          div_2exp_assign_r(minus_lb_u, minus_lb_u, 1, ROUND_NOT_NEEDED);
          // Compute `ub_u - lb_u'.
          add_assign_r(minus_lb_u, ub_u, minus_lb_u, ROUND_NOT_NEEDED);
          // Compute `ub_u - q * (ub_u - lb_u)'.
          sub_mul_assign_r(ub_u, q, minus_lb_u, ROUND_NOT_NEEDED);
          assign_r(up_approx, ub_u, ROUND_UP);
          // Deducing `u - v <= -lb_v - (q * lb_u + (1-q) * ub_u)'.
          N& m_u_minus_v = (n_v < n_u) ? m_cu[n_v + 1] : m_v[n_u];
          add_assign_r(m_u_minus_v, minus_lb_v, up_approx, ROUND_UP);
        }
      }
    }
    else {
      PPL_ASSERT(expr_u < 0);
      // If `expr_u' is negative, we can improve `-v - u'.
      neg_assign(minus_expr_u, expr_u);
      if (minus_expr_u >= sc_denom) {
        // Here q <= -1: Deducing `-v - u <= -lb_v - ub_u'.
        // We avoid to check if `ub_u' is plus infinity, because
        // it is used for the computation of `lb_v'.
        // Let half = m_cu_u / 2.
        div_2exp_assign_r(half, matrix[n_u + 1][n_u], 1, ROUND_UP);
        N& m_minus_v_minus_u = (n_v < n_u)
          ? matrix[n_u][n_v + 1]
          : m_v[n_u + 1];
        sub_assign_r(m_minus_v_minus_u, minus_lb_v, half, ROUND_UP);
      }
      else {
        // Here -1 < q < 0.
        typename OR_Matrix<N>::row_reference_type m_u = matrix[n_u];
        const N& m_u_cu = m_u[n_u + 1];
        if (!is_plus_infinity(m_u_cu)) {
          // Let `ub_u' and `lb_u' be the known upper and lower bound
          // for `u', respectively. The upper bound for `-v - u' is
          // computed as `-lb_v - ((-q)*ub_u + (1 + q)*lb_u)',
          // i.e., `minus_lb_v - lb_u + q*(ub_u - lb_u)'.
          assign_r(ub_u, matrix[n_u + 1][n_u], ROUND_NOT_NEEDED);
          div_2exp_assign_r(ub_u, ub_u, 1, ROUND_NOT_NEEDED);
          assign_r(q, expr_u, ROUND_NOT_NEEDED);
          div_assign_r(q, q, mpq_sc_denom, ROUND_NOT_NEEDED);
          assign_r(minus_lb_u, m_u[n_u + 1], ROUND_NOT_NEEDED);
          div_2exp_assign_r(minus_lb_u, minus_lb_u, 1, ROUND_NOT_NEEDED);
          // Compute `ub_u - lb_u'.
          add_assign_r(ub_u, ub_u, minus_lb_u, ROUND_NOT_NEEDED);
          // Compute `-lb_u + q*(ub_u - lb_u)'.
          add_mul_assign_r(minus_lb_u, q, ub_u, ROUND_NOT_NEEDED);
          assign_r(up_approx, minus_lb_u, ROUND_UP);
          // Deducing `-v - u <= -lb_v - ((-q) * ub_u + (1 + q) * lb_u)'.
          N& m_minus_v_minus_u = (n_v < n_u) ? m_u[n_v + 1] : m_v[n_u + 1];
          add_assign_r(m_minus_v_minus_u, minus_lb_v, up_approx, ROUND_UP);
        }
      }
    }
  }
}

template <typename T>
void
Octagonal_Shape<T>
::forget_all_octagonal_constraints(const dimension_type v_id) {
  // Forget both signed views of the variable in packed coherent storage:
  // clear their dedicated rows, then the matching cells in every later row.
  PPL_ASSERT(v_id < space_dim);
  const dimension_type n_v = 2*v_id;
  typename OR_Matrix<N>::row_iterator m_iter = matrix.row_begin() + n_v;
  typename OR_Matrix<N>::row_reference_type r_v = *m_iter;
  typename OR_Matrix<N>::row_reference_type r_cv = *(++m_iter);
  for (dimension_type h = m_iter.row_size(); h-- > 0; ) {
    assign_r(r_v[h], PLUS_INFINITY, ROUND_NOT_NEEDED);
    assign_r(r_cv[h], PLUS_INFINITY, ROUND_NOT_NEEDED);
  }
  ++m_iter;
  for (auto m_end = matrix.row_end();
       m_iter != m_end; ++m_iter) {
    typename OR_Matrix<N>::row_reference_type r = *m_iter;
    assign_r(r[n_v], PLUS_INFINITY, ROUND_NOT_NEEDED);
    assign_r(r[n_v + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
  }
}

template <typename T>
void
Octagonal_Shape<T>::unconstrain(const Variable var) {
  // Dimension-compatibility check.
  const dimension_type var_id = var.id();
  if (space_dimension() < var_id + 1) {
    throw_dimension_incompatible("unconstrain(var)", var_id + 1);
  }

  // Enforce strong closure for precision.
  strong_closure_assign();

  // If the shape is empty, this is a no-op.
  if (marked_empty()) {
    return;
  }

  forget_all_octagonal_constraints(var_id);
  // Strong closure is preserved.
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::unconstrain(const Variables_Set& vars) {
  // The cylindrification with respect to no dimensions is a no-op.
  // This case captures the only legal cylindrification in a 0-dim space.
  if (vars.empty()) {
    return;
  }

  // Dimension-compatibility check.
  const dimension_type min_space_dim = vars.space_dimension();
  if (space_dimension() < min_space_dim) {
    throw_dimension_incompatible("unconstrain(vs)", min_space_dim);
  }

  // Enforce strong closure for precision.
  strong_closure_assign();

  // If the shape is empty, this is a no-op.
  if (marked_empty()) {
    return;
  }

  for (const dimension_type variable_id : std::as_const(vars)) {
    forget_all_octagonal_constraints(variable_id);
  }
  // Strong closure is preserved.
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::refine(const Variable var,
                           const Relation_Symbol relsym,
                           const Linear_Expression& expr,
                           Coefficient_traits::const_reference denominator) {
  PPL_ASSERT(denominator != 0);
  PPL_ASSERT(space_dim >= expr.space_dimension());
  const dimension_type var_id = var.id();
  PPL_ASSERT(var_id <= space_dim);
  PPL_ASSERT(expr.coefficient(var) == 0);
  PPL_ASSERT(relsym != LESS_THAN && relsym != GREATER_THAN);

  const Coefficient& b = expr.inhomogeneous_term();
  // Number of non-zero coefficients in `expr': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;

  // Variable index of the last non-zero coefficient in `expr', if any.
  dimension_type w_id = expr.last_nonzero();

  if (w_id != 0) {
    ++t;
    if (!expr.all_zeroes(1, w_id)) {
      ++t;
    }
    --w_id;
  }

  // Now we know the form of `expr':
  // - If t == 0, then expr == b, with `b' a constant;
  // - If t == 1, then expr == a*j + b, where `j != v';
  // - If t == 2, then `expr' is of the general form.
  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const dimension_type n_var = 2*var_id;
  PPL_DIRTY_TEMP_COEFFICIENT(minus_denom);
  if (t != 0) {
    // A constant expression needs no negated denominator, which a
    // bounded Coefficient may not be able to store.
    neg_assign(minus_denom, denominator);
  }

  // Since we are only able to record octagonal differences, we can
  // precisely deal with the case of a single variable only if its
  // coefficient (taking into account the denominator) is 1.
  // If this is not the case, we fall back to the general case
  // so as to over-approximate the constraint.
  if ((t == 1) && (expr.coefficient(Variable(w_id)) != denominator)
      && (expr.coefficient(Variable(w_id)) != minus_denom)) {
    t = 2;
  }
  if (t == 0) {
    // Case 1: expr == b.
    // Add `var relsym b/denominator'. As in affine_image(), form the
    // doubled bound exactly: 2*b need not fit in a bounded Coefficient.
    add_affine_constant_bounds(var_id, b, denominator, relsym);
  }
  else if (t == 1) {
    // Value of the one and only non-zero coefficient in `expr'.
    const Coefficient& w_coeff = expr.coefficient(Variable(w_id));
    const dimension_type n_w = 2*w_id;
    switch (relsym) {
    case EQUAL:
      if (w_coeff == denominator) {
        // Add the new constraint `var - w = b/denominator'.
        if (var_id < w_id) {
          add_octagonal_constraint(n_w, n_var, b, denominator);
          add_octagonal_constraint(n_w + 1, n_var + 1, b, minus_denom);
        }
        else {
          add_octagonal_constraint(n_var + 1, n_w + 1, b, denominator);
          add_octagonal_constraint(n_var, n_w, b, minus_denom);
        }
      }
      else {
        // Add the new constraint `var + w = b/denominator'.
        if (var_id < w_id) {
          add_octagonal_constraint(n_w + 1, n_var, b, denominator);
          add_octagonal_constraint(n_w, n_var + 1, b, minus_denom);
        }
        else {
          add_octagonal_constraint(n_var + 1, n_w, b, denominator);
          add_octagonal_constraint(n_var, n_w + 1, b, minus_denom);
        }
      }
      break;
    case LESS_OR_EQUAL:
      {
        PPL_DIRTY_TEMP(N, d);
        div_round_up(d, b, denominator);
        // Note that: `w_id != v', so that `expr' is of the form
        // w_coeff * w + b, with `w_id != v'.
        if (w_coeff == denominator) {
          // Add the new constraints `v - w <= b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w, n_var, d);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w + 1, d);
          }
        }
        else if (w_coeff == minus_denom) {
          // Add the new constraints `v + w <= b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w + 1, n_var, d);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w, d);
          }
        }
        else {
          // The coefficient has neither supported unit ratio, so no octagonal bound is added.
        }
        break;
      }

    case GREATER_OR_EQUAL:
      {
        PPL_DIRTY_TEMP(N, d);
        div_round_up(d, b, minus_denom);
        // Note that: `w_id != v', so that `expr' is of the form
        // w_coeff * w + b, with `w_id != v'.
        if (w_coeff == denominator) {
          // Add the new constraint `v - w >= b/denominator',
          // i.e.,  `-v + w <= -b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w + 1, n_var + 1, d);
          }
          else {
            add_octagonal_constraint(n_var, n_w, d);
          }
        }
        else if (w_coeff == minus_denom) {
          // Add the new constraints `v + w >= b/denominator',
          // i.e.,  `-v - w <= -b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w, n_var + 1, d);
          }
          else {
            add_octagonal_constraint(n_var, n_w + 1, d);
          }
        }
        else {
          // The coefficient has neither supported unit ratio, so no octagonal bound is added.
        }
        break;
      }

    default:
      // We already dealt with the other cases.
      PPL_UNREACHABLE;
    }
  }
  else {
    // Here t == 2, so that
    // expr == a_1*x_1 + a_2*x_2 + ... + a_n*x_n + b, where n >= 2.
    const bool is_sc = (denominator > 0);
    PPL_DIRTY_TEMP_COEFFICIENT(minus_b);
    neg_assign(minus_b, b);
    const Coefficient& sc_b = is_sc ? b : minus_b;
    const Coefficient& minus_sc_b = is_sc ? minus_b : b;
    const Coefficient& sc_denom = is_sc ? denominator : minus_denom;
    const Coefficient& minus_sc_denom = is_sc ? minus_denom : denominator;
    // NOTE: here, for optimization purposes, `minus_expr' is only assigned
    // when `denominator' is negative. Do not use it unless you are sure
    // it has been correctly assigned.
    Linear_Expression minus_expr;
    if (!is_sc) {
      minus_expr = -expr;
    }
    const Linear_Expression& sc_expr = is_sc ? expr : minus_expr;

    PPL_DIRTY_TEMP(N, sum);
    // Index of variable that is unbounded in `this'.
    PPL_UNINITIALIZED(dimension_type, pinf_index);
    // Number of unbounded variables found.
    dimension_type pinf_count = 0;

    switch (relsym) {
    case EQUAL:
      {
        PPL_DIRTY_TEMP(N, neg_sum);
        // Index of variable that is unbounded in `this'.
        PPL_UNINITIALIZED(dimension_type, neg_pinf_index);
        // Number of unbounded variables found.
        dimension_type neg_pinf_count = 0;

        // Approximate the inhomogeneous term.
        assign_r(sum, sc_b, ROUND_UP);
        assign_r(neg_sum, minus_sc_b, ROUND_UP);

        // Approximate the homogeneous part of `sc_expr'.
        PPL_DIRTY_TEMP(N, coeff_i);
        PPL_DIRTY_TEMP(N, half);
        PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
        PPL_DIRTY_TEMP(N, minus_coeff_i);
        // Note: indices above `w' can be disregarded, as they all have
        // a zero coefficient in `sc_expr'.
        for (Row_iterator m_iter = m_begin,
               m_iter_end = m_begin + ((2 * w_id) + 2);
             m_iter != m_iter_end; ) {
          const dimension_type n_i = m_iter.index();
          const dimension_type id = n_i/2;
          Row_reference m_i = *m_iter;
          ++m_iter;
          Row_reference m_ci = *m_iter;
          ++m_iter;
          const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
          const int sign_i = sgn(sc_i);
          if (sign_i > 0) {
            assign_r(coeff_i, sc_i, ROUND_UP);
            // Approximating `sc_expr'.
            if (pinf_count <= 1) {
              const N& double_approx_i = m_ci[n_i];
              if (!is_plus_infinity(double_approx_i)) {
                // Let half = double_approx_i / 2.
                div_2exp_assign_r(half, double_approx_i, 1, ROUND_UP);
                add_mul_assign_r(sum, coeff_i, half, ROUND_UP);
              }
              else {
                ++pinf_count;
                pinf_index = id;
              }
            }
            // Approximating `-sc_expr'.
            if (neg_pinf_count <= 1) {
              const N& double_approx_minus_i = m_i[n_i + 1];
              if (!is_plus_infinity(double_approx_minus_i)) {
                // Let half = double_approx_minus_i / 2.
                div_2exp_assign_r(half, double_approx_minus_i, 1, ROUND_UP);
                add_mul_assign_r(neg_sum, coeff_i, half, ROUND_UP);
              }
              else {
                ++neg_pinf_count;
                neg_pinf_index = id;
              }
            }
          }
          else if (sign_i < 0) {
            neg_assign(minus_sc_i, sc_i);
            assign_r(minus_coeff_i, minus_sc_i, ROUND_UP);
            // Approximating `sc_expr'.
            if (pinf_count <= 1) {
              const N& double_approx_minus_i = m_i[n_i + 1];
              if (!is_plus_infinity(double_approx_minus_i)) {
                // Let half = double_approx_minus_i / 2.
                div_2exp_assign_r(half, double_approx_minus_i, 1, ROUND_UP);
                add_mul_assign_r(sum, minus_coeff_i, half, ROUND_UP);
              }
              else {
                ++pinf_count;
                pinf_index = id;
              }
            }
            // Approximating `-sc_expr'.
            if (neg_pinf_count <= 1) {
              const N& double_approx_i = m_ci[n_i];
              if (!is_plus_infinity(double_approx_i)) {
                // Let half = double_approx_i / 2.
                div_2exp_assign_r(half, double_approx_i, 1, ROUND_UP);
                add_mul_assign_r(neg_sum, minus_coeff_i, half, ROUND_UP);
              }
              else {
                ++neg_pinf_count;
                neg_pinf_index = id;
              }
            }
          }
          else {
            // A zero coefficient contributes nothing to either approximation.
          }
        }
        // Return immediately if no approximation could be computed.
        if ((pinf_count > 1) && (neg_pinf_count > 1)) {
          PPL_ASSERT(OK());
          return;
        }

        // In the following, strong closure will be definitely lost.
        reset_strongly_closed();

        // Exploit the upper approximation, if possible.
        if (pinf_count <= 1) {
          // Compute quotient (if needed).
          if (sc_denom != 1) {
            // Approximate the positive denominator downwards before division.
            // Unsigned integer bounds cannot encode its negative, so they
            // use direct downward conversion. Other coefficient profiles
            // round its negative upwards and negate the result, preserving
            // their existing rounding operations.
            PPL_DIRTY_TEMP(N, down_sc_denom);
            if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                          && !std::numeric_limits<coefficient_type_base>::is_signed) {
              assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
            }
            else {
              assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
              neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
            }
            div_assign_r(sum, sum, down_sc_denom, ROUND_UP);
          }
          // Add the upper bound constraint, if meaningful.
          if (pinf_count == 0) {
            // Add the constraint `v <= sum'.
            PPL_DIRTY_TEMP(N, double_sum);
            mul_2exp_assign_r(double_sum, sum, 1, ROUND_UP);
            matrix[n_var + 1][n_var] = double_sum;
            // Deduce constraints of the form `v +/- u', where `u != v'.
            deduce_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, sum);
          }
          else {
            // Here `pinf_count == 1'.
            if (pinf_index != var_id) {
              const Coefficient& ppi
                = sc_expr.coefficient(Variable(pinf_index));
              if (ppi == sc_denom) {
                // Add the constraint `v - pinf_index <= sum'.
                if (var_id < pinf_index) {
                  matrix[2*pinf_index][n_var] = sum;
                }
                else {
                  matrix[n_var + 1][(2*pinf_index) + 1] = sum;
                }
              }
              else {
                if (ppi == minus_sc_denom) {
                  // Add the constraint `v + pinf_index <= sum'.
                  if (var_id < pinf_index) {
                    matrix[(2*pinf_index) + 1][n_var] = sum;
                  }
                  else {
                    matrix[n_var + 1][2*pinf_index] = sum;
                  }
                }
              }
            }
          }
        }

        // Exploit the lower approximation, if possible.
        if (neg_pinf_count <= 1) {
          // Compute quotient (if needed).
          if (sc_denom != 1) {
            // Approximate the positive denominator downwards before division.
            // Unsigned integer bounds cannot encode its negative, so they
            // use direct downward conversion. Other coefficient profiles
            // round its negative upwards and negate the result, preserving
            // their existing rounding operations.
            PPL_DIRTY_TEMP(N, down_sc_denom);
            if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                          && !std::numeric_limits<coefficient_type_base>::is_signed) {
              assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
            }
            else {
              assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
              neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
            }
            div_assign_r(neg_sum, neg_sum, down_sc_denom, ROUND_UP);
          }
          // Add the lower bound constraint, if meaningful.
          if (neg_pinf_count == 0) {
            // Add the constraint `v >= -neg_sum', i.e., `-v <= neg_sum'.
            PPL_DIRTY_TEMP(N, double_neg_sum);
            mul_2exp_assign_r(double_neg_sum, neg_sum, 1, ROUND_UP);
            matrix[n_var][n_var + 1] = double_neg_sum;
            // Deduce constraints of the form `-v +/- u', where `u != v'.
            deduce_minus_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom,
                                       neg_sum);
          }
          else {
            // Here `neg_pinf_count == 1'.
            if (neg_pinf_index != var_id) {
              const Coefficient& npi
                = sc_expr.coefficient(Variable(neg_pinf_index));
              if (npi == sc_denom) {
                // Add the constraint `v - neg_pinf_index >= -neg_sum',
                // i.e., `neg_pinf_index - v <= neg_sum'.
                if (neg_pinf_index < var_id) {
                  matrix[n_var][2*neg_pinf_index] = neg_sum;
                }
                else {
                  matrix[(2*neg_pinf_index) + 1][n_var + 1] = neg_sum;
                }
              }
              else {
                if (npi == minus_sc_denom) {
                  // Add the constraint `v + neg_pinf_index >= -neg_sum',
                  // i.e., `-neg_pinf_index - v <= neg_sum'.
                  if (neg_pinf_index < var_id) {
                    matrix[n_var][(2*neg_pinf_index) + 1] = neg_sum;
                  }
                  else {
                    matrix[2*neg_pinf_index][n_var + 1] = neg_sum;
                  }
                }
              }
            }
          }
        }
        break;
      }

    case LESS_OR_EQUAL:
      {
        // Compute an upper approximation for `expr' into `sum',
        // taking into account the sign of `denominator'.

        // Approximate the inhomogeneous term.
        assign_r(sum, sc_b, ROUND_UP);

        // Approximate the homogeneous part of `sc_expr'.
        PPL_DIRTY_TEMP(N, coeff_i);
        PPL_DIRTY_TEMP(N, approx_i);
        PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
        // Note: indices above `w_id' can be disregarded, as they all have
        // a zero coefficient in `expr'.
        for (auto m_iter = m_begin,
               m_iter_end = m_begin + ((2 * w_id) + 2);
             m_iter != m_iter_end; ) {
          const dimension_type n_i = m_iter.index();
          const dimension_type id = n_i/2;
          row_reference m_i = *m_iter;
          ++m_iter;
          row_reference m_ci = *m_iter;
          ++m_iter;
          const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
          const int sign_i = sgn(sc_i);
          if (sign_i == 0) {
            continue;
          }
          // Choose carefully: we are approximating `sc_expr'.
          const N& double_approx_i = (sign_i > 0) ? m_ci[n_i] : m_i[n_i + 1];
          if (is_plus_infinity(double_approx_i)) {
            if (++pinf_count > 1) {
              break;
            }
            pinf_index = id;
            continue;
          }
          if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                        || std::numeric_limits<coefficient_type_base>::is_bounded) {
            div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
            // Keep the exact zero product before a coefficient can overflow.
            if (approx_i == 0) {
              continue;
            }
            // A negative selected endpoint reverses coefficient rounding.
            const Rounding_Dir coefficient_rounding
              = (std::numeric_limits<coefficient_type_base>::is_signed
                && approx_i < 0) ? ROUND_DOWN : ROUND_UP;
            if (sign_i > 0) {
              assign_r(coeff_i, sc_i, coefficient_rounding);
            }
            else {
              neg_assign(minus_sc_i, sc_i);
              assign_r(coeff_i, minus_sc_i, coefficient_rounding);
            }
          }
          else {
            if (sign_i > 0) {
              assign_r(coeff_i, sc_i, ROUND_UP);
            }
            else {
              neg_assign(minus_sc_i, sc_i);
              assign_r(coeff_i, minus_sc_i, ROUND_UP);
            }
            div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
          }
          add_mul_assign_r(sum, coeff_i, approx_i, ROUND_UP);
        }
        // Divide by the (sign corrected) denominator (if needed).
        if (sc_denom != 1) {
          // For nonnegative numerators, bound the positive denominator
          // downwards; unsigned integer storage uses direct conversion.
          PPL_DIRTY_TEMP(N, down_sc_denom);
          // A negative numerator needs an upper positive denominator.
          if (std::numeric_limits<coefficient_type_base>::is_signed
              && (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded)
              && sum < 0) {
            assign_r(down_sc_denom, sc_denom, ROUND_UP);
          }
          else if constexpr (
              std::numeric_limits<coefficient_type_base>::is_integer
              && !std::numeric_limits<coefficient_type_base>::is_signed) {
            assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
          }
          else {
            assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
            neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
          }
          div_assign_r(sum, sum, down_sc_denom, ROUND_UP);
        }

        if (pinf_count == 0
            && ((std::numeric_limits<coefficient_type_base>::is_exact
                 && !std::numeric_limits<coefficient_type_base>::is_bounded)
                || !is_plus_infinity(sum))) {
          // Add the constraint `v <= sum'.
          PPL_DIRTY_TEMP(N, double_sum);
          mul_2exp_assign_r(double_sum, sum, 1, ROUND_UP);
          add_octagonal_constraint(n_var + 1, n_var, double_sum);
          // Deduce constraints of the form `v +/- u', where `u != v'.
          deduce_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, sum);
        }
        else if (pinf_count == 1) {
          dimension_type pinf_ind = 2*pinf_index;
          if (expr.coefficient(Variable(pinf_index)) == denominator ) {
            // Add the constraint `v - pinf_index <= sum'.
            if (var_id < pinf_index) {
              add_octagonal_constraint(pinf_ind, n_var, sum);
            }
            else {
              add_octagonal_constraint(n_var + 1, pinf_ind + 1, sum);
            }
          }
          else {
            if (expr.coefficient(Variable(pinf_index)) == minus_denom) {
              // Add the constraint `v + pinf_index <= sum'.
              if (var_id < pinf_index) {
                add_octagonal_constraint(pinf_ind + 1, n_var, sum);
              }
              else {
                add_octagonal_constraint(n_var + 1, pinf_ind, sum);
              }
            }
          }
        }
        else {
          // Unbounded terms or an infinite outward sum provide no finite octagonal refinement.
        }
        break;
      }

    case GREATER_OR_EQUAL:
      {
        // Compute an upper approximation for `-sc_expr' into `sum'.
        // Note: approximating `-sc_expr' from above and then negating the
        // result is the same as approximating `sc_expr' from below.

        // Approximate the inhomogeneous term.
        assign_r(sum, minus_sc_b, ROUND_UP);

        // Approximate the homogeneous part of `-sc_expr'.
        PPL_DIRTY_TEMP(N, coeff_i);
        PPL_DIRTY_TEMP(N, approx_i);
        PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
        for (auto m_iter = m_begin,
               m_iter_end = m_begin + ((2 * w_id) + 2);
             m_iter != m_iter_end; ) {
          const dimension_type n_i = m_iter.index();
          const dimension_type id = n_i/2;
          row_reference m_i = *m_iter;
          ++m_iter;
          row_reference m_ci = *m_iter;
          ++m_iter;
          const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
          const int sign_i = sgn(sc_i);
          if (sign_i == 0) {
            continue;
          }
          // Choose carefully: we are approximating `-sc_expr'.
          const N& double_approx_i = (sign_i > 0) ? m_i[n_i + 1] : m_ci[n_i];
          if (is_plus_infinity(double_approx_i)) {
            if (++pinf_count > 1) {
              break;
            }
            pinf_index = id;
            continue;
          }
          if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                        || std::numeric_limits<coefficient_type_base>::is_bounded) {
            div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
            // Keep the exact zero product before a coefficient can overflow.
            if (approx_i == 0) {
              continue;
            }
            // A negative selected endpoint reverses coefficient rounding.
            const Rounding_Dir coefficient_rounding
              = (std::numeric_limits<coefficient_type_base>::is_signed
                && approx_i < 0) ? ROUND_DOWN : ROUND_UP;
            if (sign_i > 0) {
              assign_r(coeff_i, sc_i, coefficient_rounding);
            }
            else {
              neg_assign(minus_sc_i, sc_i);
              assign_r(coeff_i, minus_sc_i, coefficient_rounding);
            }
          }
          else {
            if (sign_i > 0) {
              assign_r(coeff_i, sc_i, ROUND_UP);
            }
            else {
              neg_assign(minus_sc_i, sc_i);
              assign_r(coeff_i, minus_sc_i, ROUND_UP);
            }
            div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
          }
          add_mul_assign_r(sum, coeff_i, approx_i, ROUND_UP);
        }

        // Divide by the (sign corrected) denominator (if needed).
        if (sc_denom != 1) {
          // For nonnegative numerators, bound the positive denominator
          // downwards; unsigned integer storage uses direct conversion.
          PPL_DIRTY_TEMP(N, down_sc_denom);
          // A negative numerator needs an upper positive denominator.
          if (std::numeric_limits<coefficient_type_base>::is_signed
              && (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded)
              && sum < 0) {
            assign_r(down_sc_denom, sc_denom, ROUND_UP);
          }
          else if constexpr (
              std::numeric_limits<coefficient_type_base>::is_integer
              && !std::numeric_limits<coefficient_type_base>::is_signed) {
            assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
          }
          else {
            assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
            neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
          }
          div_assign_r(sum, sum, down_sc_denom, ROUND_UP);
        }

        if (pinf_count == 0
            && ((std::numeric_limits<coefficient_type_base>::is_exact
                 && !std::numeric_limits<coefficient_type_base>::is_bounded)
                || !is_plus_infinity(sum))) {
          // Add the constraint `v >= -neg_sum', i.e., `-v <= neg_sum'.
          PPL_DIRTY_TEMP(N, double_sum);
          mul_2exp_assign_r(double_sum, sum, 1, ROUND_UP);
          add_octagonal_constraint(n_var, n_var + 1, double_sum);
          // Deduce constraints of the form `-v +/- u', where `u != v'.
          // No unbounded donor index exists when pinf_count is zero.
          deduce_minus_v_pm_u_bounds(var_id, dimension_type(0),
                                     sc_expr, sc_denom, sum);
        }
        else if (pinf_count == 1) {
          dimension_type pinf_ind = 2*pinf_index;
          if (expr.coefficient(Variable(pinf_index)) == denominator) {
            // Add the constraint `v - pinf_index >= -sum',
            // i.e., `pinf_index - v <= sum'.
            if (pinf_index < var_id) {
              add_octagonal_constraint(n_var, pinf_ind, sum);
            }
            else {
              add_octagonal_constraint(pinf_ind + 1, n_var + 1, sum);
            }
          }
          else {
            if (expr.coefficient(Variable(pinf_index)) == minus_denom) {
              // Add the constraint `v + pinf_index >= -sum',
              // i.e., `-pinf_index - v <= sum'.
              if (pinf_index < var_id) {
                add_octagonal_constraint(n_var, pinf_ind + 1, sum);
              }
              else {
                add_octagonal_constraint(pinf_ind, n_var + 1, sum);
              }
            }
          }
        }
        else {
          // Unbounded terms or an infinite outward sum provide no finite octagonal refinement.
        }
        break;
      }

    default:
      // We already dealt with the other cases.
      PPL_UNREACHABLE;
    }
  }
}

namespace Implementation {

namespace Octagonal_Shapes {

/*! \brief
  Returns <CODE>false</CODE> only if the native affine transfers of an
  octagon with bounded integer bounds \p T and matrix \p m cannot overflow
  for the operands \p e1, \p e2 and \p d.

  Every finite entry of the strong closure is bounded by twice the matrix
  size times the largest finite magnitude in \p m, and every intermediate
  of the transfers by eight times the squared sum of the operand magnitudes
  times that bound plus the constants. The test compares this with a
  quarter of the largest value of \p T, scanning the matrix in the native
  type.
*/
template <typename T, typename N>
bool
affine_transfer_may_overflow(const OR_Matrix<N>& m,
                             const Linear_Expression& e1,
                             const Linear_Expression& e2,
                             Coefficient_traits::const_reference d) {
  // The guard must remain exact even when the configured Coefficient or
  // the shape bound type cannot hold these comparison-only values.
  PPL_DIRTY_TEMP(mpz_class, term);
  PPL_DIRTY_TEMP(mpz_class, operands);
  PPL_DIRTY_TEMP(mpz_class, constants);
  assign_r(operands, d, ROUND_NOT_NEEDED);
  operands = abs(operands);
  constants = 0;
  for (const Linear_Expression* e : {&e1, &e2}) {
    assign_r(term, e->inhomogeneous_term(), ROUND_NOT_NEEDED);
    term = abs(term);
    constants += term;
    for (auto i = e->begin(), i_end = e->end(); i != i_end; ++i) {
      assign_r(term, *i, ROUND_NOT_NEEDED);
      term = abs(term);
      operands += term;
    }
  }
  // Largest admissible entry magnitude:
  // ((max(T) / 4) / (8 * operands^2) - constants - 2) / (2 * size).
  PPL_DIRTY_TEMP(mpz_class, threshold);
  assign_r(threshold, std::numeric_limits<T>::max(), ROUND_NOT_NEEDED);
  threshold /= 4;
  term = operands;
  term *= operands;
  term *= 8;
  threshold /= term;
  threshold -= constants;
  threshold -= 2;
  if (threshold <= 0) {
    return true;
  }
  threshold /= 2;
  assign_r(term, m.num_rows(), ROUND_NOT_NEEDED);
  threshold /= term;
  if (threshold == 0) {
    return true;
  }
  T limit = 0;
  assign_r(limit, threshold, ROUND_NOT_NEEDED);
  for (auto i = m.element_begin(), i_end = m.element_end(); i != i_end; ++i) {
    if (is_plus_infinity(*i)) {
      continue;
    }
    if (is_minus_infinity(*i) || is_not_a_number(*i)) {
      return true;
    }
    const T value = raw_value(*i);
    if (value > limit) {
      return true;
    }
    if constexpr (std::numeric_limits<T>::is_signed) {
      if (value < -limit) {
        return true;
      }
    }
  }
  return false;
}

} // namespace Octagonal_Shapes

} // namespace Implementation

template <typename T>
template <typename U>
Octagonal_Shape<T>::Octagonal_Shape(const Octagonal_Shape<U>& y, Unclosed_Copy)
  : matrix([&y]() -> const auto& {
      (void) checked_space_dimension(y.space_dim, "Octagonal_Shape(y)");
      return y.matrix;
    }()),
    space_dim(y.space_dim), status() {
}

template <typename T>
template <typename Transfer>
bool
Octagonal_Shape<T>
::affine_transfer_with_wider_bounds(const Linear_Expression& e1,
                                  const Linear_Expression& e2,
                                  Coefficient_traits::const_reference d,
                                  Transfer transfer) {
  if constexpr (std::numeric_limits<T>::is_integer
                && std::numeric_limits<T>::is_bounded) {
    if (!marked_empty() && space_dim != 0
        && Implementation::Octagonal_Shapes
             ::affine_transfer_may_overflow<T>(matrix, e1, e2, d)) {
      // Convert the stored bounds before closure in the working type.
      const auto transfer_with_bounds = [&]<typename Bound>() {
        using Working_Shape = Octagonal_Shape<Bound>;
        Working_Shape working(*this, typename Working_Shape::Unclosed_Copy{});
        transfer(working);
        if constexpr (std::is_same_v<Bound, std::int64_t>) {
          if (!working.marked_empty()) {
            using Finite_Range = Checked::Extended_Int<
              typename Native_Checked_From_Wrapper<N>::Policy, T>;
            const auto fits = [](const auto& entry) {
              const auto value = raw_value(entry);
              return is_plus_infinity(entry)
                || (value >= Finite_Range::min && value <= Finite_Range::max);
            };
            // Copying every bound exactly preserves any existing closure.
            // A clipped bound needs the normal conversion path instead.
            if (std::all_of(working.matrix.element_begin(),
                            working.matrix.element_end(), fits)) {
              Octagonal_Shape result(working, Unclosed_Copy{});
              if (working.marked_strongly_closed()) {
                result.set_strongly_closed();
              }
              m_swap(result);
              return;
            }
          }
        }
        Octagonal_Shape result(working);
        if constexpr (std::is_same_v<Bound, mpq_class>) {
          result.strong_closure_assign();
        }
        m_swap(result);
      };
      if constexpr (std::is_integral_v<T> && std::is_signed_v<T>
                    && std::numeric_limits<T>::digits <= 15
                    && (!std::numeric_limits<Coefficient>::is_bounded
                        || std::numeric_limits<Coefficient>::digits
                           >= std::numeric_limits<std::int64_t>::digits)) {
        using Wide_Bound = std::int64_t;
        if (space_dim <= Octagonal_Shape<Wide_Bound>::max_space_dimension()
            && !Implementation::Octagonal_Shapes::affine_transfer_may_overflow
                 <Wide_Bound>(matrix, e1, e2, d)) {
          transfer_with_bounds.template operator()<Wide_Bound>();
          return true;
        }
      }
      transfer_with_bounds.template operator()<mpq_class>();
      return true;
    }
  }
  return false;
}

template <typename T>
void
Octagonal_Shape<T>
::add_affine_constant_bounds(dimension_type var_id,
                            Coefficient_traits::const_reference numer,
                            Coefficient_traits::const_reference denom,
                            Relation_Symbol relsym) {
  const dimension_type index = 2 * var_id;
  PPL_DIRTY_TEMP(mpq_class, doubled);
  // A valid public coefficient may not be able to store its double.
  // Form the rational bound exactly before rounding it into the matrix.
  div_round_up(doubled, numer, denom);
  doubled *= 2;
  PPL_DIRTY_TEMP(N, bound);
  if (relsym != GREATER_OR_EQUAL) {
    assign_r(bound, doubled, ROUND_UP);
    add_octagonal_constraint(index + 1, index, bound);
  }
  if (relsym != LESS_OR_EQUAL) {
    doubled = -doubled;
    assign_r(bound, doubled, ROUND_UP);
    add_octagonal_constraint(index, index + 1, bound);
  }
}

template <typename T>
void
Octagonal_Shape<T>::affine_unit_copy(dimension_type target,
                                    dimension_type source,
                                    std::int32_t offset) {
  // Eliminate the old target's two signed nodes from the difference graph.
  // On the surviving variables the graph is coherent: any feasible pair
  // assigned to the eliminated nodes can be averaged with its complemented
  // pair to obtain opposite values. Thus eliminating the two nodes also
  // projects the octagonal constraints. Round outwards only when storing
  // the new bounds.
  using Finite_Range = Checked::Extended_Int<
    typename Native_Checked_From_Wrapper<N>::Policy, T>;
  using Bound = std::int32_t;
  constexpr Bound infinity = std::numeric_limits<Bound>::max();
  const auto read = [](const N& entry) -> Bound {
    return is_plus_infinity(entry) ? infinity : raw_value(entry);
  };
  const auto sum = [](Bound x, Bound y) -> Bound {
    // A path here has at most three edges with 8- or 16-bit weights.
    return x == infinity || y == infinity ? infinity : x + y;
  };
  const dimension_type first = 2 * target;
  const dimension_type second = first + 1;
  if (marked_strongly_closed()) {
    // The closure already contains every path through the old target.
    // Removing its two nodes therefore needs no graph projection.
    forget_all_octagonal_constraints(target);
    raw_value(matrix_at(source, first)) = static_cast<T>(offset);
    raw_value(matrix_at(first, source)) = static_cast<T>(-offset);
    reset_strongly_closed();
    incremental_strong_closure_assign(Variable(target));
    PPL_ASSERT(OK());
    return;
  }
  const Bound first_to_second = read(matrix_at(first, second));
  const Bound second_to_first = read(matrix_at(second, first));
  if (sum(first_to_second, second_to_first) < 0) {
    set_empty();
    return;
  }

  std::vector<std::array<Bound, 2>> outgoing(matrix.num_rows());
  for (dimension_type j = 0; j < matrix.num_rows(); ++j) {
    outgoing[j] = {read(matrix_at(first, j)), read(matrix_at(second, j))};
  }
  for (auto row = matrix.row_begin(), end = matrix.row_end();
       row != end; ++row) {
    const dimension_type i = row.index();
    if (i == first || i == second) {
      continue;
    }
    const Bound to_first = read(matrix_at(i, first));
    const Bound to_second = read(matrix_at(i, second));
    const Bound via_first = std::min(to_first, sum(to_second, second_to_first));
    const Bound via_second = std::min(to_second, sum(to_first, first_to_second));
    if (via_first == infinity && via_second == infinity) {
      continue;
    }
    auto entries = *row;
    for (dimension_type j = 0; j < row.row_size(); ++j) {
      if (j == first || j == second) {
        continue;
      }
      const Bound projected = std::min(sum(via_first, outgoing[j][0]),
                                       sum(via_second, outgoing[j][1]));
      N& entry = entries[j];
      if (i == j) {
        if (projected < 0) {
          set_empty();
          return;
        }
      }
      else if (projected <= Finite_Range::max && projected < read(entry)) {
        raw_value(entry) = static_cast<T>(
          std::max(projected, static_cast<Bound>(Finite_Range::min)));
      }
    }
  }

  forget_all_octagonal_constraints(target);
  // The two opposite bounds encode target = signed source + offset.
  raw_value(matrix_at(source, first)) = static_cast<T>(offset);
  raw_value(matrix_at(first, source)) = static_cast<T>(-offset);
  reset_strongly_closed();
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::affine_image(const Variable var,
                                 const Linear_Expression& expr,
                                 Coefficient_traits::const_reference
                                 denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("affine_image(v, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible("affine_image(v, e, d)", "e", expr);
  }

  // `var' should be one of the dimensions of the octagon.
  const dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("affine_image(v, e, d)", var_id + 1);
  }

  if constexpr (std::is_integral_v<T> && std::is_signed_v<T>
                && std::numeric_limits<T>::digits <= 15) {
    if (marked_empty()) {
      return;
    }
    const dimension_type end = expr.last_nonzero();
    if (denominator == 1 && end != 0 && end != var_id + 1
        && expr.all_zeroes(1, end)) {
      const auto& coefficient = expr.get(Variable(end - 1));
      if (coefficient == 1 || coefficient == -1) {
        using Finite_Range = Checked::Extended_Int<
          typename Native_Checked_From_Wrapper<N>::Policy, T>;
        std::int32_t offset;
        if (assign_r(offset, expr.inhomogeneous_term(), ROUND_CHECK) == V_EQ
            && offset >= -Finite_Range::max && offset <= Finite_Range::max
            && offset >= Finite_Range::min && -offset >= Finite_Range::min) {
          const dimension_type source = 2 * (end - 1) + (coefficient < 0);
          affine_unit_copy(var_id, source, offset);
          return;
        }
      }
    }
  }
  if (affine_transfer_with_wider_bounds(
        expr, Linear_Expression::zero(), denominator,
        [&](auto& working) {
          working.affine_image(var, expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  // Number of non-zero coefficients in `expr': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;
  // Variable-index of the last non-zero coefficient in `expr', if any.
  dimension_type w_id = expr.last_nonzero();

  if (w_id != 0) {
    ++t;
    if (!expr.all_zeroes(1, w_id)) {
      ++t;
    }
    --w_id;
  }

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;
  using std::swap;

  const dimension_type n_var = 2*var_id;
  const Coefficient& b = expr.inhomogeneous_term();

  // `w' is the variable with index `w_id'.
  // Now we know the form of `expr':
  // - If t == 0, then expr == b, with `b' a constant;
  // - If t == 1, then expr == a*w + b, where `w' can be `v' or another
  //   variable; in this second case we have to check whether `a' is
  //   equal to `denominator' or `-denominator', since otherwise we have
  //   to fall back on the general form;
  // - If t == 2, the `expr' is of the general form.

  if (t == 0) {
    // Case 1: expr == b.
    // Remove all constraints on `var'.
    forget_all_octagonal_constraints(var_id);
    add_affine_constant_bounds(var_id, b, denominator, EQUAL);
    PPL_ASSERT(OK());
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(minus_denom);
  neg_assign(minus_denom, denominator);

  if (t == 1) {
    // The one and only non-zero homogeneous coefficient in `expr'.
    const Coefficient& w_coeff = expr.coefficient(Variable(w_id));
    if ((w_coeff == denominator) || (w_coeff == minus_denom)) {
      // Case 2: expr = w_coeff*w + b, with w_coeff = +/- denominator.
      if (w_id == var_id) {
        // Here `expr' is of the form: +/- denominator * v + b.
        const bool sign_symmetry = (w_coeff != denominator);
        if (!sign_symmetry && (b == 0)) {
          // The transformation is the identity function.
          return;
        }
        // Translate all the constraints on `var' adding or
        // subtracting the value `b/denominator'.
        PPL_DIRTY_TEMP(N, d);
        div_round_up(d, b, denominator);
        PPL_DIRTY_TEMP(N, minus_d);
        div_round_up(minus_d, b, minus_denom);
        if (sign_symmetry) {
          swap(d, minus_d);
        }
        if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                      && std::numeric_limits<coefficient_type_base>::is_bounded
                      && std::numeric_limits<coefficient_type_base>::is_signed) {
          if (b != 0) {
            reset_strongly_closed();
          }
        }
        const row_iterator m_begin = matrix.row_begin();
        const row_iterator m_end = matrix.row_end();
        row_iterator m_iter = m_begin + n_var;
        row_reference m_v = *m_iter;
        ++m_iter;
        row_reference m_cv = *m_iter;
        ++m_iter;
        // NOTE: delay update of unary constraints on `var'.
        for (dimension_type j = n_var; j-- > 0; ) {
          N& m_v_j = m_v[j];
          add_assign_r(m_v_j, m_v_j, minus_d, ROUND_UP);
          N& m_cv_j = m_cv[j];
          add_assign_r(m_cv_j, m_cv_j, d, ROUND_UP);
          if (sign_symmetry) {
            swap(m_v_j, m_cv_j);
          }
        }
        for ( ; m_iter != m_end; ++m_iter) {
          row_reference m_i = *m_iter;
          N& m_i_v = m_i[n_var];
          add_assign_r(m_i_v, m_i_v, d, ROUND_UP);
          N& m_i_cv = m_i[n_var + 1];
          add_assign_r(m_i_cv, m_i_cv, minus_d, ROUND_UP);
          if (sign_symmetry) {
            swap(m_i_v, m_i_cv);
          }
        }
        // Now update unary constraints on var.
        mul_2exp_assign_r(d, d, 1, ROUND_UP);
        N& m_cv_v = m_cv[n_var];
        add_assign_r(m_cv_v, m_cv_v, d, ROUND_UP);
        mul_2exp_assign_r(minus_d, minus_d, 1, ROUND_UP);
        N& m_v_cv = m_v[n_var + 1];
        add_assign_r(m_v_cv, m_v_cv, minus_d, ROUND_UP);
        if (sign_symmetry) {
          swap(m_cv_v, m_v_cv);
        }
        // Signed bounded-integer translation can expose saturated bounds.
      }
      else {
        // Here `w != var', so that `expr' is of the form
        // +/-denominator * w + b.
        // Remove all constraints on `var'.
        forget_all_octagonal_constraints(var_id);
        const dimension_type n_w = 2*w_id;
        // Add the new constraint `var - w = b/denominator'.
        if (w_coeff == denominator) {
          if (var_id < w_id) {
            add_octagonal_constraint(n_w, n_var, b, denominator);
            add_octagonal_constraint(n_w + 1, n_var + 1, b, minus_denom);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w + 1, b, denominator);
            add_octagonal_constraint(n_var, n_w, b, minus_denom);
          }
        }
        else {
          // Add the new constraint `var + w = b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w + 1, n_var, b, denominator);
            add_octagonal_constraint(n_w, n_var + 1, b, minus_denom);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w, b, denominator);
            add_octagonal_constraint(n_var, n_w + 1, b, minus_denom);
          }
        }
        incremental_strong_closure_assign(var);
      }
      PPL_ASSERT(OK());
      return;
    }
  }

  // General case.
  // Either t == 2, so that
  // expr == a_1*x_1 + a_2*x_2 + ... + a_n*x_n + b, where n >= 2,
  // or t == 1, expr == a*w + b, but a <> +/- denominator.
  // We will remove all the constraints on `var' and add back
  // constraints providing upper and lower bounds for `var'.

  // Compute upper approximations for `expr' and `-expr'
  // into `pos_sum' and `neg_sum', respectively, taking into account
  // the sign of `denominator'.
  // Note: approximating `-expr' from above and then negating the
  // result is the same as approximating `expr' from below.
  const bool is_sc = (denominator > 0);
  const Coefficient& sc_denom = is_sc ? denominator : minus_denom;
  const Coefficient& minus_sc_denom = is_sc ? minus_denom : denominator;
  // NOTE: here, for optimization purposes, `minus_expr' is only assigned
  // when `denominator' is negative. Do not use it unless you are sure
  // it has been correctly assigned.
  Linear_Expression minus_expr;
  if (!is_sc) {
    minus_expr = expr;
    minus_expr.set_inhomogeneous_term(0);
    minus_expr = -minus_expr;
  }
  const Linear_Expression& sc_expr = is_sc ? expr : minus_expr;

  PPL_DIRTY_TEMP(N, pos_sum);
  PPL_DIRTY_TEMP(N, neg_sum);
  // Indices of the variables that are unbounded in `this->matrix'.
  PPL_UNINITIALIZED(dimension_type, pos_pinf_index);
  PPL_UNINITIALIZED(dimension_type, neg_pinf_index);
  // Number of unbounded variables found.
  dimension_type pos_pinf_count = 0;
  dimension_type neg_pinf_count = 0;

  // Approximate the inhomogeneous term.
  // The negated constant may exceed the configured Coefficient range
  // even when the bound and the final result are representable.
  PPL_DIRTY_TEMP(mpz_class, minus_b);
  assign_r(minus_b, b, ROUND_NOT_NEEDED);
  minus_b = -minus_b;
  assign_r(is_sc ? pos_sum : neg_sum, b, ROUND_UP);
  assign_r(is_sc ? neg_sum : pos_sum, minus_b, ROUND_UP);

  // Approximate the homogeneous part of `sc_expr'.
  PPL_DIRTY_TEMP(N, coeff_i);
  PPL_DIRTY_TEMP(N, minus_coeff_i);
  PPL_DIRTY_TEMP(N, half);
  PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
  // Note: indices above `w' can be disregarded, as they all have
  // a zero coefficient in `sc_expr'.
  const row_iterator m_begin = matrix.row_begin();
  for (Row_iterator m_iter = m_begin, m_iter_end = m_begin + ((2 * w_id) + 2);
       m_iter != m_iter_end; ) {
    const dimension_type n_i = m_iter.index();
    const dimension_type id = n_i/2;
    Row_reference m_i = *m_iter;
    ++m_iter;
    Row_reference m_ci = *m_iter;
    ++m_iter;
    const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
    const int sign_i = sgn(sc_i);
    if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded) {
      if (sign_i == 0) {
        continue;
      }
      // Convert only for a nonzero selected endpoint, rounding the
      // magnitude in the direction that gives an upper product bound.
      // Reuse the conversion when both products need the same direction.
      Rounding_Dir coeff_dir = ROUND_NOT_NEEDED;
      bool coeff_exact = false;
      if (pos_pinf_count <= 1) {
        const N& double_up = (sign_i > 0) ? m_ci[n_i] : m_i[n_i + 1];
        if (!is_plus_infinity(double_up)) {
          div_2exp_assign_r(half, double_up, 1, ROUND_UP);
          if (half != 0) {
            if (sign_i < 0) {
              neg_assign(minus_sc_i, sc_i);
            }
            coeff_dir
              = (std::numeric_limits<coefficient_type_base>::is_signed
                && half < 0) ? ROUND_DOWN : ROUND_UP;
            const Result r
              = assign_r(coeff_i, (sign_i > 0) ? sc_i : minus_sc_i, coeff_dir);
            coeff_exact = result_relation(r) == VR_EQ;
            add_mul_assign_r(pos_sum, coeff_i, half, ROUND_UP);
          }
        }
        else {
          ++pos_pinf_count;
          pos_pinf_index = id;
        }
      }
      if (neg_pinf_count <= 1) {
        const N& double_up = (sign_i > 0) ? m_i[n_i + 1] : m_ci[n_i];
        if (!is_plus_infinity(double_up)) {
          div_2exp_assign_r(half, double_up, 1, ROUND_UP);
          if (half != 0) {
            const Rounding_Dir dir
              = (std::numeric_limits<coefficient_type_base>::is_signed
                && half < 0) ? ROUND_DOWN : ROUND_UP;
            if ((coeff_dir != dir) && !coeff_exact) {
              if ((coeff_dir == ROUND_NOT_NEEDED) && (sign_i < 0)) {
                neg_assign(minus_sc_i, sc_i);
              }
              assign_r(coeff_i, (sign_i > 0) ? sc_i : minus_sc_i, dir);
            }
            add_mul_assign_r(neg_sum, coeff_i, half, ROUND_UP);
          }
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
      continue;
    }
    if (sign_i > 0) {
      assign_r(coeff_i, sc_i, ROUND_UP);
      // Approximating `sc_expr'.
      if (pos_pinf_count <= 1) {
        const N& double_up_approx_i = m_ci[n_i];
        if (!is_plus_infinity(double_up_approx_i)) {
          // Let half = double_up_approx_i / 2.
          div_2exp_assign_r(half, double_up_approx_i, 1, ROUND_UP);
          add_mul_assign_r(pos_sum, coeff_i, half, ROUND_UP);
        }
        else {
          ++pos_pinf_count;
          pos_pinf_index = id;
        }
      }
      // Approximating `-sc_expr'.
      if (neg_pinf_count <= 1) {
        const N& double_up_approx_minus_i = m_i[n_i + 1];
        if (!is_plus_infinity(double_up_approx_minus_i)) {
          // Let half = double_up_approx_minus_i / 2.
          div_2exp_assign_r(half, double_up_approx_minus_i, 1, ROUND_UP);
          add_mul_assign_r(neg_sum, coeff_i, half, ROUND_UP);
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
    }
    else if (sign_i < 0) {
      neg_assign(minus_sc_i, sc_i);
      assign_r(minus_coeff_i, minus_sc_i, ROUND_UP);
      // Approximating `sc_expr'.
      if (pos_pinf_count <= 1) {
        const N& double_up_approx_minus_i = m_i[n_i + 1];
        if (!is_plus_infinity(double_up_approx_minus_i)) {
          // Let half = double_up_approx_minus_i / 2.
          div_2exp_assign_r(half, double_up_approx_minus_i, 1, ROUND_UP);
          add_mul_assign_r(pos_sum, minus_coeff_i, half, ROUND_UP);
        }
        else {
          ++pos_pinf_count;
          pos_pinf_index = id;
        }
      }
      // Approximating `-sc_expr'.
      if (neg_pinf_count <= 1) {
        const N& double_up_approx_i = m_ci[n_i];
        if (!is_plus_infinity(double_up_approx_i)) {
          // Let half = double_up_approx_i / 2.
          div_2exp_assign_r(half, double_up_approx_i, 1, ROUND_UP);
          add_mul_assign_r(neg_sum, minus_coeff_i, half, ROUND_UP);
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
    }
    else {
      // A zero coefficient contributes nothing to either approximation.
    }
  }

  // Remove all constraints on `var'.
  forget_all_octagonal_constraints(var_id);
  // Return immediately if no approximation could be computed.
  if ((pos_pinf_count > 1) && (neg_pinf_count > 1)) {
    PPL_ASSERT(OK());
    return;
  }

  // In the following, strong closure will be definitely lost.
  reset_strongly_closed();

  // Exploit the upper approximation, if possible.
  if (pos_pinf_count <= 1) {
    // Compute quotient (if needed).
    if (sc_denom != 1) {
      // A negative upper numerator needs an upward denominator; a
      // nonnegative one needs a downward denominator. Unsigned profiles
      // convert the positive denominator directly.
      PPL_DIRTY_TEMP(N, down_sc_denom);
      if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                    && !std::numeric_limits<coefficient_type_base>::is_signed) {
        assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
      }
      else if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                         || std::numeric_limits<coefficient_type_base>::is_bounded) {
        assign_r(down_sc_denom, sc_denom,
                 (pos_sum < 0) ? ROUND_UP : ROUND_DOWN);
      }
      else {
        assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
        neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
      }
      div_assign_r(pos_sum, pos_sum, down_sc_denom, ROUND_UP);
    }
    // Add the upper bound constraint, if meaningful.
    if (pos_pinf_count == 0) {
      // Infinite outward sums carry no finite bound for these deductions.
      if ((std::numeric_limits<coefficient_type_base>::is_exact
           && !std::numeric_limits<coefficient_type_base>::is_bounded)
          || !is_plus_infinity(pos_sum)) {
        // Add the constraint `v <= pos_sum'.
        PPL_DIRTY_TEMP(N, double_pos_sum);
        mul_2exp_assign_r(double_pos_sum, pos_sum, 1, ROUND_UP);
        matrix[n_var + 1][n_var] = double_pos_sum;
        // Deduce constraints of the form `v +/- u', where `u != v'.
        deduce_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, pos_sum);
      }
    }
    else {
      // Here `pos_pinf_count == 1'.
      if (pos_pinf_index != var_id) {
        const Coefficient& ppi = sc_expr.coefficient(Variable(pos_pinf_index));
        if (ppi == sc_denom) {
          // Add the constraint `v - pos_pinf_index <= pos_sum'.
          if (var_id < pos_pinf_index) {
            matrix[2*pos_pinf_index][n_var] = pos_sum;
          }
          else {
            matrix[n_var + 1][(2*pos_pinf_index) + 1] = pos_sum;
          }
        }
        else {
          if (ppi == minus_sc_denom) {
            // Add the constraint `v + pos_pinf_index <= pos_sum'.
            if (var_id < pos_pinf_index) {
              matrix[(2*pos_pinf_index) + 1][n_var] = pos_sum;
            }
            else {
              matrix[n_var + 1][2*pos_pinf_index] = pos_sum;
            }
          }
        }
      }
    }
  }

  // Exploit the lower approximation, if possible.
  if (neg_pinf_count <= 1) {
    // Compute quotient (if needed).
    if (sc_denom != 1) {
      // A negative upper numerator needs an upward denominator; a
      // nonnegative one needs a downward denominator. Unsigned profiles
      // convert the positive denominator directly.
      PPL_DIRTY_TEMP(N, down_sc_denom);
      if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                    && !std::numeric_limits<coefficient_type_base>::is_signed) {
        assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
      }
      else if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                         || std::numeric_limits<coefficient_type_base>::is_bounded) {
        assign_r(down_sc_denom, sc_denom,
                 (neg_sum < 0) ? ROUND_UP : ROUND_DOWN);
      }
      else {
        assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
        neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
      }
      div_assign_r(neg_sum, neg_sum, down_sc_denom, ROUND_UP);
    }
    // Add the lower bound constraint, if meaningful.
    if (neg_pinf_count == 0) {
      // Infinite outward sums carry no finite bound for these deductions.
      if ((std::numeric_limits<coefficient_type_base>::is_exact
           && !std::numeric_limits<coefficient_type_base>::is_bounded)
          || !is_plus_infinity(neg_sum)) {
        // Add the constraint `v >= -neg_sum', i.e., `-v <= neg_sum'.
        PPL_DIRTY_TEMP(N, double_neg_sum);
        mul_2exp_assign_r(double_neg_sum, neg_sum, 1, ROUND_UP);
        matrix[n_var][n_var + 1] = double_neg_sum;
        // Deduce constraints of the form `-v +/- u', where `u != v'.
        deduce_minus_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, neg_sum);
      }
    }
    else {
      // Here `neg_pinf_count == 1'.
      if (neg_pinf_index != var_id) {
        const Coefficient& npi = sc_expr.coefficient(Variable(neg_pinf_index));
        if (npi == sc_denom) {
          // Add the constraint `v - neg_pinf_index >= -neg_sum',
          // i.e., `neg_pinf_index - v <= neg_sum'.
          if (neg_pinf_index < var_id) {
            matrix[n_var][2*neg_pinf_index] = neg_sum;
          }
          else {
            matrix[(2*neg_pinf_index) + 1][n_var + 1] = neg_sum;
          }
        }
        else {
          if (npi == minus_sc_denom) {
            // Add the constraint `v + neg_pinf_index >= -neg_sum',
            // i.e., `-neg_pinf_index - v <= neg_sum'.
            if (neg_pinf_index < var_id) {
              matrix[n_var][(2*neg_pinf_index) + 1] = neg_sum;
            }
            else {
              matrix[2*neg_pinf_index][n_var + 1] = neg_sum;
            }
          }
        }
      }
    }
  }

  incremental_strong_closure_assign(var);
  PPL_ASSERT(OK());
}
/*!
  @satisfies PPL-SPEC-001236 */
template <typename T>
template <typename Interval_Info>
void
Octagonal_Shape<T>::affine_form_image(const Variable var,
                    const Linear_Form< Interval<T, Interval_Info> >& lf) {
  // Check that T is a floating point type.
  static_assert(!std::numeric_limits<T>::is_exact,
                "Octagonal_Shape<T>::affine_form_image(Variable, Linear_Form):"
                " T is not a floating point type.");

  // Dimension-compatibility checks.
  // The dimension of `lf' should not be greater than the dimension
  // of `*this'.
  const dimension_type lf_space_dim = lf.space_dimension();
  if (space_dim < lf_space_dim) {
    throw_dimension_incompatible("affine_form_image(v, l)", "l", lf);
  }

  // `var' should be one of the dimensions of the octagon.
  const dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("affine_form_image(v, l)", var.id() + 1);
  }

  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  typedef Interval<T, Interval_Info> FP_Interval_Type;
  if constexpr (Interval_Info::may_be_empty) {
    if (lf.inhomogeneous_term().is_empty()) {
      set_empty();
      return;
    }
  }

  // Number of non-zero coefficients in `lf': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;
  // Variable-index of the last non-zero coefficient in `lf', if any.
  dimension_type w_id = 0;

  // Get information about the number of non-zero coefficients in `lf'.
  for (dimension_type i = lf_space_dim; i-- > 0; ) {
    const FP_Interval_Type& coefficient = lf.coefficient(Variable(i));
    if (coefficient != 0) {
      if constexpr (Interval_Info::may_be_empty) {
        if (coefficient.is_empty()) {
          set_empty();
          return;
        }
      }
      if (t++ == 1) {
        if constexpr (Interval_Info::may_be_empty) {
          while (i != 0) {
            if (lf.coefficient(Variable(--i)).is_empty()) {
              set_empty();
              return;
            }
          }
        }
        break;
      }
      else {
        w_id = i;
      }
    }
  }

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  using std::swap;

  const dimension_type n_var = 2*var_id;
  const FP_Interval_Type& b = lf.inhomogeneous_term();

  // `w' is the variable with index `w_id'.
  // Now we know the form of `lf':
  // - If t == 0, then lf == [lb, ub];
  // - If t == 1, then lf == a*w + [lb, ub], where `w' can be `v' or another
  //   variable;
  // - If t == 2, the `lf' is of the general form.

  PPL_DIRTY_TEMP(N, b_ub);
  assign_r(b_ub, b.upper(), ROUND_NOT_NEEDED);
  PPL_DIRTY_TEMP(N, b_mlb);
  neg_assign_r(b_mlb, b.lower(), ROUND_NOT_NEEDED);

  if (t == 0) {
    // Case 1: lf = [lb, ub].
    forget_all_octagonal_constraints(var_id);
    mul_2exp_assign_r(b_mlb, b_mlb, 1, ROUND_UP);
    mul_2exp_assign_r(b_ub, b_ub, 1, ROUND_UP);
    // Add the constraint `var >= lb && var <= ub'.
    add_octagonal_constraint(n_var + 1, n_var, b_ub);
    add_octagonal_constraint(n_var, n_var + 1, b_mlb);
    PPL_ASSERT(OK());
    return;
  }

  // True if `b' is in [0, 0].
  bool is_b_zero = (b_mlb == 0 && b_ub == 0);

  if (t == 1) {
    // The one and only non-zero homogeneous coefficient in `lf'.
    const FP_Interval_Type& w_coeff = lf.coefficient(Variable(w_id));
    // True if `w_coeff' is in [1, 1].
    bool is_w_coeff_one = (w_coeff == 1);
    // True if `w_coeff' is in [-1, -1].
    bool is_w_coeff_minus_one = (w_coeff == -1);
    if (is_w_coeff_one || is_w_coeff_minus_one) {
      // Case 2: lf = w_coeff*w + b, with w_coeff = [+/-1, +/-1].
      if (w_id == var_id) {
        // Here lf = w_coeff*v + b, with w_coeff = [+/-1, +/-1].
        if (is_w_coeff_one && is_b_zero) {
          // The transformation is the identity function.
          return;
        }
        // Translate all the constraints on `var' by adding the value
        // `b_ub' or subtracting the value `b_lb'.
        if (is_w_coeff_minus_one) {
          swap(b_ub, b_mlb);
        }
        const row_iterator m_begin = matrix.row_begin();
        const row_iterator m_end = matrix.row_end();
        row_iterator m_iter = m_begin + n_var;
        row_reference m_v = *m_iter;
        ++m_iter;
        row_reference m_cv = *m_iter;
        ++m_iter;
        // NOTE: delay update of unary constraints on `var'.
        for (dimension_type j = n_var; j-- > 0; ) {
          N& m_v_j = m_v[j];
          add_assign_r(m_v_j, m_v_j, b_mlb, ROUND_UP);
          N& m_cv_j = m_cv[j];
          add_assign_r(m_cv_j, m_cv_j, b_ub, ROUND_UP);
          if (is_w_coeff_minus_one) {
            swap(m_v_j, m_cv_j);
          }
        }
        for ( ; m_iter != m_end; ++m_iter) {
          row_reference m_i = *m_iter;
          N& m_i_v = m_i[n_var];
          add_assign_r(m_i_v, m_i_v, b_ub, ROUND_UP);
          N& m_i_cv = m_i[n_var + 1];
          add_assign_r(m_i_cv, m_i_cv, b_mlb, ROUND_UP);
          if (is_w_coeff_minus_one) {
            swap(m_i_v, m_i_cv);
          }
        }
        // Now update unary constraints on var.
        mul_2exp_assign_r(b_ub, b_ub, 1, ROUND_UP);
        N& m_cv_v = m_cv[n_var];
        add_assign_r(m_cv_v, m_cv_v, b_ub, ROUND_UP);
        mul_2exp_assign_r(b_mlb, b_mlb, 1, ROUND_UP);
        N& m_v_cv = m_v[n_var + 1];
        add_assign_r(m_v_cv, m_v_cv, b_mlb, ROUND_UP);
        if (is_w_coeff_minus_one) {
          swap(m_cv_v, m_v_cv);
        }
        // Note: strong closure is preserved.
      }
      else {
        // Here `w != var', so that `lf' is of the form
        // [+/-1, +/-1] * w + b.
        // Remove all constraints on `var'.
        forget_all_octagonal_constraints(var_id);
        const dimension_type n_w = 2*w_id;
        if (is_w_coeff_one) {
          // Add the new constraints `var - w >= b_lb'
          // `and var - w <= b_ub'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w, n_var, b_ub);
            add_octagonal_constraint(n_w + 1, n_var + 1, b_mlb);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w + 1, b_ub);
            add_octagonal_constraint(n_var, n_w, b_mlb);
          }
        }
        else {
          // Add the new constraints `var + w >= b_lb'
          // `and var + w <= b_ub'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w + 1, n_var, b_ub);
            add_octagonal_constraint(n_w, n_var + 1, b_mlb);
          }
          else {
            add_octagonal_constraint(n_var + 1, n_w, b_ub);
            add_octagonal_constraint(n_var, n_w + 1, b_mlb);
          }
        }
        incremental_strong_closure_assign(var);
      }
      PPL_ASSERT(OK());
      return;
    }
  }

  // General case.
  // Either t == 2, so that
  // expr == i_1*x_1 + i_2*x_2 + ... + i_n*x_n + b, where n >= 2,
  // or t == 1, expr == i*w + b, but i <> [+/-1, +/-1].

  // In the following, strong closure will be definitely lost.
  reset_strongly_closed();

  Linear_Form<FP_Interval_Type> minus_lf(lf);
  minus_lf.negate();

  // Declare temporaries outside the loop.
  PPL_DIRTY_TEMP(N, upper_bound);

  row_iterator m_iter = matrix.row_begin();
  m_iter += n_var;
  row_reference var_ite = *m_iter;
  ++m_iter;
  row_reference var_cv_ite = *m_iter;
  ++m_iter;
  row_iterator m_end = matrix.row_end();

  // Update binary constraints on var FIRST.
  for (dimension_type curr_var = var_id,
         n_curr_var = n_var - 2; curr_var-- > 0; ) {
    Variable current(curr_var);
    linear_form_upper_bound(lf + current, upper_bound);
    assign_r(var_cv_ite[n_curr_var], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(lf - current, upper_bound);
    assign_r(var_cv_ite[n_curr_var + 1], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(minus_lf + current, upper_bound);
    assign_r(var_ite[n_curr_var], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(minus_lf - current, upper_bound);
    assign_r(var_ite[n_curr_var + 1], upper_bound, ROUND_NOT_NEEDED);
    n_curr_var -= 2;
  }
  for (dimension_type curr_var = var_id + 1; m_iter != m_end; ++m_iter) {
    row_reference m_v_ite = *m_iter;
    ++m_iter;
    row_reference m_cv_ite = *m_iter;
    Variable current(curr_var);
    linear_form_upper_bound(lf + current, upper_bound);
    assign_r(m_cv_ite[n_var], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(lf - current, upper_bound);
    assign_r(m_v_ite[n_var], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(minus_lf + current, upper_bound);
    assign_r(m_cv_ite[n_var + 1], upper_bound, ROUND_NOT_NEEDED);
    linear_form_upper_bound(minus_lf - current, upper_bound);
    assign_r(m_v_ite[n_var + 1], upper_bound, ROUND_NOT_NEEDED);
    ++curr_var;
  }

  // Finally, update unary constraints on var.
  PPL_DIRTY_TEMP(N, lf_ub);
  linear_form_upper_bound(lf, lf_ub);
  PPL_DIRTY_TEMP(N, minus_lf_ub);
  linear_form_upper_bound(minus_lf, minus_lf_ub);
  mul_2exp_assign_r(lf_ub, lf_ub, 1, ROUND_UP);
  assign_r(matrix[n_var + 1][n_var], lf_ub, ROUND_NOT_NEEDED);
  mul_2exp_assign_r(minus_lf_ub, minus_lf_ub, 1, ROUND_UP);
  assign_r(matrix[n_var][n_var + 1], minus_lf_ub, ROUND_NOT_NEEDED);

  PPL_ASSERT(OK());
}
/*!
  @satisfies PPL-SPEC-001236
  @satisfies PPL-SPEC-001237 */
template <typename T>
template <typename Interval_Info>
void
Octagonal_Shape<T>::
linear_form_upper_bound(const Linear_Form< Interval<T, Interval_Info> >& lf,
                        N& result) const {

  // Check that T is a floating point type.
  static_assert(!std::numeric_limits<T>::is_exact,
                "Octagonal_Shape<T>::linear_form_upper_bound:"
                " T not a floating point type.");

  const dimension_type lf_space_dimension = lf.space_dimension();
  PPL_ASSERT(lf_space_dimension <= space_dim);

  typedef Interval<T, Interval_Info> FP_Interval_Type;

  PPL_DIRTY_TEMP(N, curr_lb);
  PPL_DIRTY_TEMP(N, curr_ub);
  PPL_DIRTY_TEMP(N, curr_var_ub);
  PPL_DIRTY_TEMP(N, curr_minus_var_ub);

  PPL_DIRTY_TEMP(N, first_comparison_term);
  PPL_DIRTY_TEMP(N, second_comparison_term);

  PPL_DIRTY_TEMP(N, negator);

  assign_r(result, lf.inhomogeneous_term().upper(), ROUND_NOT_NEEDED);

  for (dimension_type curr_var = 0, n_var = 0; curr_var < lf_space_dimension;
       ++curr_var) {
    const FP_Interval_Type& curr_coefficient =
                            lf.coefficient(Variable(curr_var));
    assign_r(curr_lb, curr_coefficient.lower(), ROUND_NOT_NEEDED);
    assign_r(curr_ub, curr_coefficient.upper(), ROUND_NOT_NEEDED);
    if ((curr_lb != 0) || (curr_ub != 0)) {
      assign_r(curr_var_ub, matrix[n_var + 1][n_var], ROUND_NOT_NEEDED);
      div_2exp_assign_r(curr_var_ub, curr_var_ub, 1, ROUND_UP);
      neg_assign_r(curr_minus_var_ub, matrix[n_var][n_var + 1],
                   ROUND_NOT_NEEDED);
      div_2exp_assign_r(curr_minus_var_ub, curr_minus_var_ub, 1, ROUND_DOWN);
      // Optimize the most common case: curr = +/-[1, 1].
      if (curr_lb == 1 && curr_ub == 1) {
        add_assign_r(result, result, std::max(curr_var_ub, curr_minus_var_ub),
                     ROUND_UP);
      }
      else if (curr_lb == -1 && curr_ub == -1) {
        neg_assign_r(negator, std::min(curr_var_ub, curr_minus_var_ub),
                     ROUND_NOT_NEEDED);
        add_assign_r(result, result, negator, ROUND_UP);
      }
      else {
        // A zero endpoint contributes zero, including when the other
        // factor is an unbounded endpoint of a derived interval form.
        const bool var_ub_nonzero = (curr_var_ub != 0);
        const bool var_lb_nonzero = (curr_minus_var_ub != 0);
        const bool coeff_ub_nonzero = (curr_ub != 0);
        const bool coeff_lb_nonzero = (curr_lb != 0);
        assign_r(first_comparison_term, 0, ROUND_NOT_NEEDED);
        assign_r(second_comparison_term, 0, ROUND_NOT_NEEDED);
        if (var_ub_nonzero && coeff_ub_nonzero) {
          add_mul_assign_r(first_comparison_term, curr_var_ub, curr_ub,
                           ROUND_UP);
        }
        if (var_ub_nonzero && coeff_lb_nonzero) {
          add_mul_assign_r(second_comparison_term, curr_var_ub, curr_lb,
                           ROUND_UP);
        }
        assign_r(first_comparison_term, std::max(first_comparison_term,
                                                 second_comparison_term),
                 ROUND_NOT_NEEDED);
        assign_r(second_comparison_term, 0, ROUND_NOT_NEEDED);
        if (var_lb_nonzero && coeff_ub_nonzero) {
          add_mul_assign_r(second_comparison_term, curr_minus_var_ub, curr_ub,
                           ROUND_UP);
        }
        assign_r(first_comparison_term, std::max(first_comparison_term,
                                                 second_comparison_term),
                 ROUND_NOT_NEEDED);
        assign_r(second_comparison_term, 0, ROUND_NOT_NEEDED);
        if (var_lb_nonzero && coeff_lb_nonzero) {
          add_mul_assign_r(second_comparison_term, curr_minus_var_ub, curr_lb,
                           ROUND_UP);
        }
        assign_r(first_comparison_term, std::max(first_comparison_term,
                                                 second_comparison_term),
                 ROUND_NOT_NEEDED);

        add_assign_r(result, result, first_comparison_term, ROUND_UP);
      }
    }

    n_var += 2;
  }
}

template <typename T>
void
Octagonal_Shape<T>::affine_preimage(const Variable var,
                                    const Linear_Expression& expr,
                                    Coefficient_traits::const_reference
                                    denominator) {

  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("affine_preimage(v, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible("affine_preimage(v, e, d)", "e", expr);
  }

  // `var' should be one of the dimensions of the octagon.
  dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("affine_preimage(v, e, d)", var_id + 1);
  }

  if (affine_transfer_with_wider_bounds(
        expr, Linear_Expression::zero(), denominator,
        [&](auto& working) {
          working.affine_preimage(var, expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  const Coefficient& b = expr.inhomogeneous_term();

  // Number of non-zero coefficients in `expr': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;

  // Variable-index of the last non-zero coefficient in `expr', if any.
  dimension_type w_id = expr.last_nonzero();

  if (w_id != 0) {
    ++t;
    if (!expr.all_zeroes(1, w_id)) {
      ++t;
    }
    --w_id;
  }

  // `w' is the variable with index `w_id'.
  // Now we know the form of `expr':
  // - If t == 0, then expr == b, with `b' a constant;
  // - If t == 1, then expr == a*w + b, where `w' can be `v' or another
  //   variable; in this second case we have to check whether `a' is
  //   equal to `denominator' or `-denominator', since otherwise we have
  //   to fall back on the general form;
  // - If t == 2, the `expr' is of the general form.

  if (t == 0) {
    // Case 1: expr = n; remove all constraints on `var'.
    forget_all_octagonal_constraints(var_id);
    PPL_ASSERT(OK());
    return;
  }

  if (t == 1) {
    // Value of the one and only non-zero coefficient in `expr'.
    const Coefficient& w_coeff = expr.coefficient(Variable(w_id));
    if ((w_coeff == denominator) || (w_coeff == -denominator)) {
      // Case 2: expr = w_coeff*w + b, with w_coeff = +/- denominator.
      if (w_id == var_id) {
        // Apply affine_image() on the inverse of this transformation.
        affine_image(var, denominator*var - b, w_coeff);
      }
      else {
        // `expr == w_coeff*w + b', where `w != var'.
        // Remove all constraints on `var'.
        forget_all_octagonal_constraints(var_id);
        PPL_ASSERT(OK());
      }
      return;
    }
  }
  // General case.
  // Either t == 2, so that
  // expr = a_1*x_1 + a_2*x_2 + ... + a_n*x_n + b, where n >= 2,
  // or t = 1, expr = a*w + b, but a <> +/- denominator.
  const Coefficient& coeff_v = expr.coefficient(var);
  if (coeff_v != 0) {
    if (coeff_v > 0) {
      // The transformation is invertible.
      Linear_Expression inverse = ((coeff_v + denominator)*var);
      inverse -= expr;
      affine_image(var, inverse, coeff_v);
    }
    else {
      // The transformation is invertible.
      PPL_DIRTY_TEMP_COEFFICIENT(minus_coeff_v);
      neg_assign(minus_coeff_v, coeff_v);
      Linear_Expression inverse = ((minus_coeff_v - denominator)*var);
      inverse += expr;
      affine_image(var, inverse, minus_coeff_v);
    }
  }
  else {
    // The transformation is not invertible: all constraints on `var' are lost.
    forget_all_octagonal_constraints(var_id);
    PPL_ASSERT(OK());
  }
}

template <typename T>
void
Octagonal_Shape<T>
::generalized_affine_image(const Variable var,
                           const Relation_Symbol relsym,
                           const Linear_Expression&  expr ,
                           Coefficient_traits::const_reference denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(v, r, e, d)", "e",
                                 expr);
  }

  // `var' should be one of the dimensions of the octagon.
  dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("generalized_affine_image(v, r, e, d)",
                                 var_id + 1);
  }

  // The relation symbol cannot be a strict relation symbol.
  if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_image(v, r, e, d)",
                           "r is the disequality relation symbol");
  }

  if (relsym == EQUAL) {
    // The relation symbol is "=":
    // this is just an affine image computation.
    affine_image(var, expr, denominator);
    return;
  }

  if (affine_transfer_with_wider_bounds(
        expr, Linear_Expression::zero(), denominator,
        [&](auto& working) {
          working.generalized_affine_image(var, relsym, expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  // Number of non-zero coefficients in `expr': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;
  // Variable-index of the last non-zero coefficient in `expr', if any.
  dimension_type w_id = expr.last_nonzero();

  if (w_id != 0) {
    ++t;
    if (!expr.all_zeroes(1, w_id)) {
      ++t;
    }
    --w_id;
  }

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const row_iterator m_end = matrix.row_end();
  const dimension_type n_var = 2*var_id;
  const Coefficient& b = expr.inhomogeneous_term();

  // `w' is the variable with index `w_id'.
  // Now we know the form of `expr':
  // - If t == 0, then expr == b, with `b' a constant;
  // - If t == 1, then expr == a*w + b, where `w' can be `v' or another
  //   variable; in this second case we have to check whether `a' is
  //   equal to `denominator' or `-denominator', since otherwise we have
  //   to fall back on the general form;
  // - If t == 2, the `expr' is of the general form.

  if (t == 0) {
    // Case 1: expr = b.
    forget_all_octagonal_constraints(var_id);
    reset_strongly_closed();
    add_affine_constant_bounds(var_id, b, denominator, relsym);
    PPL_ASSERT(OK());
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(minus_denom);
  neg_assign(minus_denom, denominator);

  if (t == 1) {
    // The one and only non-zero homogeneous coefficient in `expr'.
    const Coefficient& w_coeff = expr.coefficient(Variable(w_id));
    if ((w_coeff == denominator) || (w_coeff == minus_denom)) {
      // Case 2: expr == w_coeff*w + b, with w_coeff == +/- denominator.
      switch (relsym) {
      case LESS_OR_EQUAL:
        {
          PPL_DIRTY_TEMP(N, d);
          div_round_up(d, b, denominator);
          if (w_id == var_id) {
            // Here `expr' is of the form: +/- denominator * v + b.
            // Strong closure is not preserved.
            reset_strongly_closed();
            if (w_coeff == denominator) {
              // Translate all the constraints of the form `v - w <= cost'
              // into the constraint `v - w <= cost + b/denominator';
              // forget each constraint `w - v <= cost1'.
              row_iterator m_iter = m_begin + n_var;
              row_reference m_v = *m_iter;
              N& m_v_cv = m_v[n_var + 1];
              ++m_iter;
              row_reference m_cv = *m_iter;
              N& m_cv_v = m_cv[n_var];
              ++m_iter;
              // NOTE: delay update of m_v_cv and m_cv_v.
              for ( ; m_iter != m_end; ++m_iter) {
                row_reference m_i = *m_iter;
                N& m_i_v = m_i[n_var];
                add_assign_r(m_i_v, m_i_v, d, ROUND_UP);
                assign_r(m_i[n_var + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              for (dimension_type k = n_var; k-- > 0; ) {
                assign_r(m_v[k], PLUS_INFINITY, ROUND_NOT_NEEDED);
                add_assign_r(m_cv[k], m_cv[k], d, ROUND_UP);
              }
              mul_2exp_assign_r(d, d, 1, ROUND_UP);
              add_assign_r(m_cv_v, m_cv_v, d, ROUND_UP);
              assign_r(m_v_cv, PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
            else {
              // Here `w_coeff == -denominator'.
              // For v' <= -v + b/denominator, each old bound
              // -v +/- w <= c gives v' +/- w <= c + b/denominator.
              // Read each old bound before forgetting its direction.
              row_iterator m_iter = m_begin + n_var;
              row_reference m_v = *m_iter;
              row_reference m_cv = *(++m_iter);
              for (dimension_type k = n_var; k-- > 0; ) {
                add_assign_r(m_cv[k], m_v[k], d, ROUND_UP);
                assign_r(m_v[k], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              for (++m_iter; m_iter != m_end; ++m_iter) {
                row_reference m_i = *m_iter;
                add_assign_r(m_i[n_var], m_i[n_var + 1], d, ROUND_UP);
                assign_r(m_i[n_var + 1], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              // Unary bounds encode twice the target variable.
              N& m_v_cv = m_v[n_var + 1];
              mul_2exp_assign_r(d, d, 1, ROUND_UP);
              add_assign_r(m_cv[n_var], m_v_cv, d, ROUND_UP);
              assign_r(m_v_cv, PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
          }
          else {
            // Here `w != v', so that `expr' is the form
            // +/- denominator*w + b.
            // Remove all constraints on `v'.
            forget_all_octagonal_constraints(var_id);
            const dimension_type n_w = 2*w_id;
            if (w_coeff == denominator) {
              // Add the new constraint `v - w <= b/denominator'.
              if (var_id < w_id) {
                add_octagonal_constraint(n_w, n_var, b, denominator);
              }
              else {
                add_octagonal_constraint(n_var + 1, n_w + 1, b, denominator);
              }
            }
            else {
              // Add the new constraint `v + w <= b/denominator'.
              if (var_id < w_id) {
                add_octagonal_constraint(n_w + 1, n_var, b, denominator);
              }
              else {
                add_octagonal_constraint(n_var + 1, n_w, b, denominator);
              }
            }
          }
          break;
        }

      case GREATER_OR_EQUAL:
        {
          PPL_DIRTY_TEMP(N, d);
          div_round_up(d, b, minus_denom);
          if (w_id == var_id) {
            // Here `expr' is of the form: +/- denominator * v + b.
            // Strong closure is not preserved.
            reset_strongly_closed();
            if (w_coeff == denominator) {
              // Translate each constraint `w - v <= cost'
              // into the constraint `w - v <= cost - b/denominator';
              // forget each constraint `v - w <= cost1'.
              row_iterator m_iter = m_begin + n_var;
              row_reference m_v = *m_iter;
              N& m_v_cv = m_v[n_var + 1];
              ++m_iter;
              row_reference m_cv = *m_iter;
              N& m_cv_v = m_cv[n_var];
              ++m_iter;
              // NOTE: delay update of m_v_cv and m_cv_v.
              for ( ; m_iter != m_end; ++m_iter) {
                row_reference m_i = *m_iter;
                assign_r(m_i[n_var], PLUS_INFINITY, ROUND_NOT_NEEDED);
                add_assign_r(m_i[n_var + 1], m_i[n_var + 1], d, ROUND_UP);
              }
              for (dimension_type k = n_var; k-- > 0; ) {
                add_assign_r(m_v[k], m_v[k], d, ROUND_UP);
                assign_r(m_cv[k], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              mul_2exp_assign_r(d, d, 1, ROUND_UP);
              add_assign_r(m_v_cv, m_v_cv, d, ROUND_UP);
              assign_r(m_cv_v, PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
            else {
              // Here `w_coeff == -denominator'.
              // For v' >= -v + b/denominator, each old bound
              // v +/- w <= c gives -v' +/- w <= c - b/denominator.
              // Here `d' approximates -b/denominator from above.
              row_iterator m_iter = m_begin + n_var;
              row_reference m_v = *m_iter;
              row_reference m_cv = *(++m_iter);
              for (dimension_type k = n_var; k-- > 0; ) {
                add_assign_r(m_v[k], m_cv[k], d, ROUND_UP);
                assign_r(m_cv[k], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              for (++m_iter; m_iter != m_end; ++m_iter) {
                row_reference m_i = *m_iter;
                add_assign_r(m_i[n_var + 1], m_i[n_var], d, ROUND_UP);
                assign_r(m_i[n_var], PLUS_INFINITY, ROUND_NOT_NEEDED);
              }
              // Unary bounds encode twice the target variable.
              N& m_cv_v = m_cv[n_var];
              mul_2exp_assign_r(d, d, 1, ROUND_UP);
              add_assign_r(m_v[n_var + 1], m_cv_v, d, ROUND_UP);
              assign_r(m_cv_v, PLUS_INFINITY, ROUND_NOT_NEEDED);
            }
          }
          else {
            // Here `w != v', so that `expr' is of the form
            // +/-denominator * w + b, with `w != v'.
            // Remove all constraints on `v'.
            forget_all_octagonal_constraints(var_id);
            const dimension_type n_w = 2*w_id;
            // We have got an expression of the following form:
            // var1 + n, with `var1' != `var'.
            // We remove all constraints of the form `var (+/- var1) >= const'
            // and we add the new constraint `var +/- var1 >= n/denominator'.
            if (w_coeff == denominator) {
              // Add the new constraint `var - w >= b/denominator',
              // i.e., `w - var <= -b/denominator'.
              if (var_id < w_id) {
                add_octagonal_constraint(n_w + 1, n_var + 1, b, minus_denom);
              }
              else {
                add_octagonal_constraint(n_var, n_w, b, minus_denom);
              }
            }
            else {
              // Add the new constraint `var + w >= b/denominator',
              // i.e., `-w - var <= -b/denominator'.
              if (var_id < w_id) {
                add_octagonal_constraint(n_w, n_var + 1, b, minus_denom);
              }
              else {
                add_octagonal_constraint(n_var, n_w + 1, b, minus_denom);
              }
            }
          }
          break;
        }

      default:
        // We already dealt with the other cases.
        PPL_UNREACHABLE;
      }
      PPL_ASSERT(OK());
      return;
    }
  }

  // General case.
  // Either t == 2, so that
  // expr == a_1*x_1 + a_2*x_2 + ... + a_n*x_n + b, where n >= 2,
  // or t == 1, expr == a*w + b, but a <> +/- denominator.
  // We will remove all the constraints on `v' and add back
  // a constraint providing an upper or a lower bound for `v'
  // (depending on `relsym').
  const bool is_sc = (denominator > 0);
  PPL_DIRTY_TEMP_COEFFICIENT(minus_b);
  neg_assign(minus_b, b);
  const Coefficient& sc_b = is_sc ? b : minus_b;
  const Coefficient& minus_sc_b = is_sc ? minus_b : b;
  const Coefficient& sc_denom = is_sc ? denominator : minus_denom;
  const Coefficient& minus_sc_denom = is_sc ? minus_denom : denominator;
  // NOTE: here, for optimization purposes, `minus_expr' is only assigned
  // when `denominator' is negative. Do not use it unless you are sure
  // it has been correctly assigned.
  Linear_Expression minus_expr;
  if (!is_sc) {
    minus_expr = -expr;
  }
  const Linear_Expression& sc_expr = is_sc ? expr : minus_expr;

  PPL_DIRTY_TEMP(N, sum);
  // Index of variable that is unbounded in `this->matrix'.
  PPL_UNINITIALIZED(dimension_type, pinf_index);
  // Number of unbounded variables found.
  dimension_type pinf_count = 0;

  switch (relsym) {
  case LESS_OR_EQUAL:
    {
      // Compute an upper approximation for `sc_expr' into `sum'.

      // Approximate the inhomogeneous term.
      assign_r(sum, sc_b, ROUND_UP);
      // Approximate the homogeneous part of `sc_expr'.
      PPL_DIRTY_TEMP(N, coeff_i);
      PPL_DIRTY_TEMP(N, approx_i);
      PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
      // Note: indices above `w' can be disregarded, as they all have
      // a zero coefficient in `sc_expr'.
      for (Row_iterator m_iter = m_begin, m_iter_end = m_begin + ((2 * w_id) + 2);
           m_iter != m_iter_end; ) {
        const dimension_type n_i = m_iter.index();
        const dimension_type id = n_i/2;
        Row_reference m_i = *m_iter;
        ++m_iter;
        Row_reference m_ci = *m_iter;
        ++m_iter;
        const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
        const int sign_i = sgn(sc_i);
        if (sign_i == 0) {
          continue;
        }
        // Choose carefully: we are approximating `sc_expr'.
        const N& double_approx_i = (sign_i > 0) ? m_ci[n_i] : m_i[n_i + 1];
        if (is_plus_infinity(double_approx_i)) {
          if (++pinf_count > 1) {
            break;
          }
          pinf_index = id;
          continue;
        }
        if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                      || std::numeric_limits<coefficient_type_base>::is_bounded) {
          div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
          // Keep the exact zero product before a coefficient can overflow.
          if (approx_i == 0) {
            continue;
          }
          // A negative selected endpoint reverses coefficient rounding.
          const Rounding_Dir coefficient_rounding
            = (std::numeric_limits<coefficient_type_base>::is_signed
              && approx_i < 0) ? ROUND_DOWN : ROUND_UP;
          if (sign_i > 0) {
            assign_r(coeff_i, sc_i, coefficient_rounding);
          }
          else {
            neg_assign(minus_sc_i, sc_i);
            assign_r(coeff_i, minus_sc_i, coefficient_rounding);
          }
        }
        else {
          if (sign_i > 0) {
            assign_r(coeff_i, sc_i, ROUND_UP);
          }
          else {
            neg_assign(minus_sc_i, sc_i);
            assign_r(coeff_i, minus_sc_i, ROUND_UP);
          }
          div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
        }
        add_mul_assign_r(sum, coeff_i, approx_i, ROUND_UP);
      }
      // Remove all constraints on `v'.
      forget_all_octagonal_constraints(var_id);
      reset_strongly_closed();
      // Return immediately if no approximation could be computed.
      if (pinf_count > 1) {
        PPL_ASSERT(OK());
        return;
      }

      // Divide by the (sign corrected) denominator (if needed).
      if (sc_denom != 1) {
        // An upper quotient bound rounds its denominator up for negative numerators.
        // Otherwise unsigned integer bounds use direct downward conversion;
        // other profiles preserve the existing upward-only rounding operations.
        PPL_DIRTY_TEMP(N, approx_sc_denom);
        if (!std::numeric_limits<coefficient_type_base>::is_bounded
            || (sum >= 0)) {
          if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                        && !std::numeric_limits<coefficient_type_base>::is_signed) {
            assign_r(approx_sc_denom, sc_denom, ROUND_DOWN);
          }
          else {
            assign_r(approx_sc_denom, minus_sc_denom, ROUND_UP);
            neg_assign_r(approx_sc_denom, approx_sc_denom, ROUND_UP);
          }
        }
        else {
          assign_r(approx_sc_denom, sc_denom, ROUND_UP);
        }
        div_assign_r(sum, sum, approx_sc_denom, ROUND_UP);
      }

      if (pinf_count == 0
          && ((std::numeric_limits<coefficient_type_base>::is_exact
               && !std::numeric_limits<coefficient_type_base>::is_bounded)
              || !is_plus_infinity(sum))) {
        // Add the constraint `v <= pos_sum'.
        PPL_DIRTY_TEMP(N, double_sum);
        mul_2exp_assign_r(double_sum, sum, 1, ROUND_UP);
        matrix[n_var + 1][n_var] = double_sum;
        // Deduce constraints of the form `v +/- u', where `u != v'.
        deduce_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, sum);
      }
      else if (pinf_count == 1) {
        if (pinf_index != var_id) {
          const Coefficient& pi = expr.coefficient(Variable(pinf_index));
          if (pi == denominator ) {
            // Add the constraint `v - pinf_index <= sum'.
            if (var_id < pinf_index) {
              matrix[2*pinf_index][n_var] = sum;
            }
            else {
              matrix[n_var + 1][(2*pinf_index) + 1] = sum;
            }
          }
          else {
            if (pi == minus_denom) {
              // Add the constraint `v + pinf_index <= sum'.
              if (var_id < pinf_index) {
                matrix[(2*pinf_index) + 1][n_var] = sum;
              }
              else {
                matrix[n_var + 1][2*pinf_index] = sum;
              }
            }
          }
        }
      }
      else {
        // Unbounded terms or an infinite outward sum provide no finite octagonal image bound.
      }
      break;
    }

  case GREATER_OR_EQUAL:
    {
      // Compute an upper approximation for `-sc_expr' into `sum'.
      // Note: approximating `-sc_expr' from above and then negating the
      // result is the same as approximating `sc_expr' from below.

      // Approximate the inhomogeneous term.
      assign_r(sum, minus_sc_b, ROUND_UP);
      PPL_DIRTY_TEMP(N, coeff_i);
      PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
      PPL_DIRTY_TEMP(N, approx_i);
      // Approximate the homogeneous part of `-sc_expr'.
      for (Row_iterator m_iter = m_begin, m_iter_end = m_begin + ((2 * w_id) + 2);
           m_iter != m_iter_end; ) {
        const dimension_type n_i = m_iter.index();
        const dimension_type id = n_i/2;
        Row_reference m_i = *m_iter;
        ++m_iter;
        Row_reference m_ci = *m_iter;
        ++m_iter;
        const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
        const int sign_i = sgn(sc_i);
        if (sign_i == 0) {
          continue;
        }
        // Choose carefully: we are approximating `-sc_expr'.
        const N& double_approx_i = (sign_i > 0) ? m_i[n_i + 1] : m_ci[n_i];
        if (is_plus_infinity(double_approx_i)) {
          if (++pinf_count > 1) {
            break;
          }
          pinf_index = id;
          continue;
        }
        if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                      || std::numeric_limits<coefficient_type_base>::is_bounded) {
          div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
          // Keep the exact zero product before a coefficient can overflow.
          if (approx_i == 0) {
            continue;
          }
          // A negative selected endpoint reverses coefficient rounding.
          const Rounding_Dir coefficient_rounding
            = (std::numeric_limits<coefficient_type_base>::is_signed
              && approx_i < 0) ? ROUND_DOWN : ROUND_UP;
          if (sign_i > 0) {
            assign_r(coeff_i, sc_i, coefficient_rounding);
          }
          else {
            neg_assign(minus_sc_i, sc_i);
            assign_r(coeff_i, minus_sc_i, coefficient_rounding);
          }
        }
        else {
          if (sign_i > 0) {
            assign_r(coeff_i, sc_i, ROUND_UP);
          }
          else {
            neg_assign(minus_sc_i, sc_i);
            assign_r(coeff_i, minus_sc_i, ROUND_UP);
          }
          div_2exp_assign_r(approx_i, double_approx_i, 1, ROUND_UP);
        }
        add_mul_assign_r(sum, coeff_i, approx_i, ROUND_UP);
      }

      // Remove all constraints on `var'.
      forget_all_octagonal_constraints(var_id);
      reset_strongly_closed();
      // Return immediately if no approximation could be computed.
      if (pinf_count > 1) {
        PPL_ASSERT(OK());
        return;
      }

      // Divide by the (sign corrected) denominator (if needed).
      if (sc_denom != 1) {
        // An upper quotient bound rounds its denominator up for negative numerators.
        // Otherwise unsigned integer bounds use direct downward conversion;
        // other profiles preserve the existing upward-only rounding operations.
        PPL_DIRTY_TEMP(N, approx_sc_denom);
        if (!std::numeric_limits<coefficient_type_base>::is_bounded
            || (sum >= 0)) {
          if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                        && !std::numeric_limits<coefficient_type_base>::is_signed) {
            assign_r(approx_sc_denom, sc_denom, ROUND_DOWN);
          }
          else {
            assign_r(approx_sc_denom, minus_sc_denom, ROUND_UP);
            neg_assign_r(approx_sc_denom, approx_sc_denom, ROUND_UP);
          }
        }
        else {
          assign_r(approx_sc_denom, sc_denom, ROUND_UP);
        }
        div_assign_r(sum, sum, approx_sc_denom, ROUND_UP);
      }

      if (pinf_count == 0
          && ((std::numeric_limits<coefficient_type_base>::is_exact
               && !std::numeric_limits<coefficient_type_base>::is_bounded)
              || !is_plus_infinity(sum))) {
        // Add the constraint `v >= -neg_sum', i.e., `-v <= neg_sum'.
        PPL_DIRTY_TEMP(N, double_sum);
        mul_2exp_assign_r(double_sum, sum, 1, ROUND_UP);
        matrix[n_var][n_var + 1] = double_sum;
        // Deduce constraints of the form `-v +/- u', where `u != v'.
        // Enable the stronger cutoff only for unbounded exact rationals.
        // With no infinite donor, pinf_index has no assigned donor index.
        if constexpr (std::numeric_limits<coefficient_type_base>::is_exact
                      && !std::numeric_limits<coefficient_type_base>::is_bounded
                      && !std::numeric_limits<coefficient_type_base>::is_integer) {
          deduce_minus_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, sum);
        }
        else {
          // Preserve the prior default cutoff without an unassigned index.
          deduce_minus_v_pm_u_bounds(var_id, dimension_type(0),
                                    sc_expr, sc_denom, sum);
        }
      }
      else if (pinf_count == 1) {
        if (pinf_index != var_id) {
          const Coefficient& pi = expr.coefficient(Variable(pinf_index));
          if (pi == denominator) {
            // Add the constraint `v - pinf_index >= -sum',
            // i.e., `pinf_index - v <= sum'.
            if (pinf_index < var_id) {
              matrix[n_var][2*pinf_index] = sum;
            }
            else {
              matrix[(2*pinf_index) + 1][n_var + 1] = sum;
            }
          }
          else {
            if (pi == minus_denom) {
              // Add the constraint `v + pinf_index >= -sum',
              // i.e., `-pinf_index - v <= sum'.
              if (pinf_index < var_id) {
                matrix[n_var][(2*pinf_index) + 1] = sum;
              }
              else {
                matrix[2*pinf_index][n_var + 1] = sum;
              }
            }
          }
        }
      }
      else {
        // Unbounded terms or an infinite outward sum provide no finite octagonal image bound.
      }
      break;
    }

  default:
    // We already dealt with the other cases.
    PPL_UNREACHABLE;
  }
  incremental_strong_closure_assign(var);
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::generalized_affine_image(const Linear_Expression& lhs,
                                             const Relation_Symbol relsym,
                                             const Linear_Expression& rhs) {
  // Dimension-compatibility checks.
  // The dimension of `lhs' should not be greater than the dimension
  // of `*this'.
  dimension_type lhs_space_dim = lhs.space_dimension();
  if (space_dim < lhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(e1, r, e2)",
                                 "e1", lhs);
  }
  // The dimension of `rhs' should not be greater than the dimension
  // of `*this'.
  const dimension_type rhs_space_dim = rhs.space_dimension();
  if (space_dim < rhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_image(e1, r, e2)",
                                 "e2", rhs);
  }

  // Strict relation symbols are not admitted for octagons.
  if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
    throw_invalid_argument("generalized_affine_image(e1, r, e2)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_image(e1, r, e2)",
                           "r is the disequality relation symbol");
  }

  if (affine_transfer_with_wider_bounds(
        lhs, rhs, Coefficient_one(),
        [&](auto& working) {
          working.generalized_affine_image(lhs, relsym, rhs);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty.
  if (marked_empty()) {
    return;
  }

  // Number of non-zero coefficients in `lhs': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t_lhs = 0;
  // Index of the last non-zero coefficient in `lhs', if any.
  dimension_type j_lhs = lhs.last_nonzero();

  if (j_lhs != 0) {
    ++t_lhs;
    if (!lhs.all_zeroes(1, j_lhs)) {
      ++t_lhs;
    }
    --j_lhs;
  }

  const Coefficient& b_lhs = lhs.inhomogeneous_term();

  if (t_lhs == 0) {
    // Every coordinate is framed: refine the guard, including consequences
    // of constraints outside the domain's native constraint language.
    switch (relsym) {
    case LESS_OR_EQUAL:
      refine_affine_guard(lhs <= rhs);
      break;
    case EQUAL:
      refine_affine_guard(lhs == rhs);
      break;
    case GREATER_OR_EQUAL:
      refine_affine_guard(lhs >= rhs);
      break;
    default:
      // We already dealt with the other cases.
      PPL_UNREACHABLE;
    }
  }

  else if (t_lhs == 1) {
    // Here `lhs == a_lhs * v + b_lhs'.
    // Independently from the form of `rhs', we can exploit the
    // method computing generalized affine images for a single variable.
    Variable v(j_lhs);
    // Compute a sign-corrected relation symbol.
    const Coefficient& denom = lhs.coefficient(v);
    Relation_Symbol new_relsym = relsym;
    if (denom < 0) {
      if (relsym == LESS_OR_EQUAL) {
        new_relsym = GREATER_OR_EQUAL;
      }
      else if (relsym == GREATER_OR_EQUAL) {
        new_relsym = LESS_OR_EQUAL;
      }
      else {
        // Equality is unchanged by negating both sides of the relation.
      }
    }
    Linear_Expression expr = rhs - b_lhs;
    generalized_affine_image(v, new_relsym, expr, denom);
  }
  else {
    // Here `lhs' is of the general form, having at least two variables.
    // Compute the set of variables occurring in `lhs'.
    std::vector<Variable> lhs_vars;
    for (auto i = lhs.begin(), i_end = lhs.end();
          i != i_end; ++i) {
      lhs_vars.push_back(i.variable());
    }

    // Save old-state extrema before any left-hand coordinate is forgotten.
    // Only a representable two-coordinate left expression can contribute
    // new constraints in this domain; other updated coordinates remain free.
    dimension_type num_vars = 0;
    dimension_type first = 0;
    dimension_type second = 0;
    PPL_DIRTY_TEMP_COEFFICIENT(coefficient);
    PPL_DIRTY_TEMP_COEFFICIENT(term);
    PPL_DIRTY_TEMP_COEFFICIENT(upper_n);
    PPL_DIRTY_TEMP_COEFFICIENT(upper_d);
    PPL_DIRTY_TEMP_COEFFICIENT(lower_n);
    PPL_DIRTY_TEMP_COEFFICIENT(lower_d);
    bool upper_bounded = false;
    bool lower_bounded = false;
    bool included = false;
    if (Octagonal_Shape_Helper::extract_octagonal_difference(
        lhs <= 0, lhs_space_dim, num_vars, first, second, coefficient, term)) {
      if (relsym != GREATER_OR_EQUAL) {
        upper_bounded = maximize(rhs, upper_n, upper_d, included);
      }
      if (relsym != LESS_OR_EQUAL) {
        lower_bounded = minimize(rhs, lower_n, lower_d, included);
      }
    }
    const dimension_type num_common_dims = std::min(lhs_space_dim, rhs_space_dim);
    if (!lhs.have_a_common_variable(rhs, Variable(0), Variable(num_common_dims))) {
      // `lhs' and `rhs' variables are disjoint.
      // Existentially quantify all variables in the lhs.
      for (dimension_type i = lhs_vars.size(); i-- > 0; ) {
        dimension_type lhs_vars_i = lhs_vars[i].id();
        forget_all_octagonal_constraints(lhs_vars_i);
      }
      // Constrain the left hand side expression so that it is related to
      // the right hand side expression as dictated by `relsym'.
      // A nonrepresentable full relation is ignored here; the saved scalar
      // bounds below retain its representable left-expression consequences.
      switch (relsym) {
      case LESS_OR_EQUAL:
        refine_no_check(lhs <= rhs);
        break;
      case EQUAL:
        refine_no_check(lhs == rhs);
        break;
      case GREATER_OR_EQUAL:
        refine_no_check(lhs >= rhs);
        break;
      default:
        // We already dealt with the other cases.
        PPL_UNREACHABLE;
      }
    }
    else {
      // The old right-hand expression may mention coordinates being reset.
      for (dimension_type i = lhs_vars.size(); i-- > 0; ) {
        dimension_type lhs_vars_i = lhs_vars[i].id();
        forget_all_octagonal_constraints(lhs_vars_i);
      }
    }
    if (upper_bounded) {
      refine_no_check(upper_d * lhs <= upper_n);
    }
    if (lower_bounded) {
      refine_no_check(lower_d * lhs >= lower_n);
    }
  }

  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::bounded_affine_image(const Variable var,
                                         const Linear_Expression& lb_expr,
                                         const Linear_Expression& ub_expr,
                                         Coefficient_traits::const_reference
                                         denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("bounded_affine_image(v, lb, ub, d)", "d == 0");
  }

  // `var' should be one of the dimensions of the octagon.
  const dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 var_id + 1);
  }

  // The dimension of `lb_expr' and `ub_expr' should not be
  // greater than the dimension of `*this'.
  const dimension_type lb_space_dim = lb_expr.space_dimension();
  if (space_dim < lb_space_dim) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 "lb", lb_expr);
  }
  const dimension_type ub_space_dim = ub_expr.space_dimension();
  if (space_dim < ub_space_dim) {
    throw_dimension_incompatible("bounded_affine_image(v, lb, ub, d)",
                                 "ub", ub_expr);
  }

  if (affine_transfer_with_wider_bounds(
        lb_expr, ub_expr, denominator,
        [&](auto& working) {
          working.bounded_affine_image(var, lb_expr, ub_expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  // Number of non-zero coefficients in `lb_expr': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t = 0;
  // Variable-index of the last non-zero coefficient in `lb_expr', if any.
  dimension_type w_id = lb_expr.last_nonzero();

  if (w_id != 0) {
    ++t;
    if (!lb_expr.all_zeroes(1, w_id)) {
      ++t;
    }
    --w_id;
  }

  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const dimension_type n_var = 2*var_id;
  const Coefficient& b = lb_expr.inhomogeneous_term();

  // `w' is the variable with index `w_id'.
  // Now we know the form of `lb_expr':
  // - If t == 0, then lb_expr == b, with `b' a constant;
  // - If t == 1, then lb_expr == a*w + b, where `w' can be `v' or another
  //   variable; in this second case we have to check whether `a' is
  //   equal to `denominator' or `-denominator', since otherwise we have
  //   to fall back on the general form;
  // - If t == 2, the `lb_expr' is of the general form.

  if (t == 0) {
    // Case 1: lb_expr == b.
    generalized_affine_image(var,
                             LESS_OR_EQUAL,
                             ub_expr,
                             denominator);
    add_affine_constant_bounds(var_id, b, denominator, GREATER_OR_EQUAL);
    PPL_ASSERT(OK());
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(minus_denom);
  neg_assign(minus_denom, denominator);

  if (t == 1) {
    // The one and only non-zero homogeneous coefficient in `lb_expr'.
    const Coefficient& w_coeff = lb_expr.coefficient(Variable(w_id));
    if ((w_coeff == denominator) || (w_coeff == minus_denom)) {
      // Case 2: lb_expr = w_coeff*w + b, with w_coeff = +/- denominator.
      if (w_id == var_id) {
        // Here `var' occurs in `lb_expr'.
        // To ease the computation, we add an additional dimension.
        const Variable new_var(space_dim);
        add_space_dimensions_and_embed(1);
        // Constrain the new dimension to be equal to `lb_expr'.
        // Here `lb_expr' is of the form: +/- denominator * v + b.
        affine_image(new_var, lb_expr, denominator);
        // Enforce the strong closure for precision.
        strong_closure_assign();
        PPL_ASSERT(!marked_empty());
        // Apply the affine upper bound.
        generalized_affine_image(var,
                                 LESS_OR_EQUAL,
                                 ub_expr,
                                 denominator);
        // Now apply the affine lower bound, as recorded in `new_var'
        refine_no_check(var >= new_var);
        // Remove the temporarily added dimension.
        remove_higher_space_dimensions(space_dim-1);
        return;
      }
      else {
        // Apply the affine upper bound.
        generalized_affine_image(var,
                                 LESS_OR_EQUAL,
                                 ub_expr,
                                 denominator);
        // Here `w != var', so that `lb_expr' is of the form
        // +/-denominator * w + b.
        const dimension_type n_w = 2*w_id;
        // Add the new constraint `var - w >= b/denominator'.
        if (w_coeff == denominator) {
          if (var_id < w_id) {
            add_octagonal_constraint(n_w + 1, n_var + 1, b, minus_denom);
          }
          else {
            add_octagonal_constraint(n_var, n_w, b, minus_denom);
          }
        }
        else {
          // Add the new constraint `var + w >= b/denominator'.
          if (var_id < w_id) {
            add_octagonal_constraint(n_w, n_var + 1, b, minus_denom);
          }
          else {
            add_octagonal_constraint(n_var, n_w + 1, b, minus_denom);
          }
        }
        PPL_ASSERT(OK());
        return;
      }
    }
  }

  // General case.
  // Either t == 2, so that
  // expr == a_1*x_1 + a_2*x_2 + ... + a_n*x_n + b, where n >= 2,
  // or t == 1, expr == a*w + b, but a <> +/- denominator.
  // We will remove all the constraints on `var' and add back
  // constraints providing upper and lower bounds for `var'.

  // Compute upper approximations for `expr' and `-expr'
  // into `pos_sum' and `neg_sum', respectively, taking into account
  // the sign of `denominator'.
  // Note: approximating `-expr' from above and then negating the
  // result is the same as approximating `expr' from below.
  const bool is_sc = (denominator > 0);
  const Coefficient& sc_denom = is_sc ? denominator : minus_denom;
  const Coefficient& minus_sc_denom = is_sc ? minus_denom : denominator;
  // NOTE: here, for optimization purposes, `minus_expr' is only assigned
  // when `denominator' is negative. Do not use it unless you are sure
  // it has been correctly assigned.
  Linear_Expression minus_expr;
  if (!is_sc) {
    minus_expr = lb_expr;
    minus_expr.set_inhomogeneous_term(0);
    minus_expr = -minus_expr;
  }
  const Linear_Expression& sc_expr = is_sc ? lb_expr : minus_expr;

  PPL_DIRTY_TEMP(N, neg_sum);
  // Indices of the variables that are unbounded in `this->matrix'.
  PPL_UNINITIALIZED(dimension_type, neg_pinf_index);
  // Number of unbounded variables found.
  dimension_type neg_pinf_count = 0;

  // Approximate the inhomogeneous term.
  // The negated constant may exceed the configured Coefficient range.
  if (is_sc) {
    PPL_DIRTY_TEMP(mpz_class, minus_b);
    assign_r(minus_b, b, ROUND_NOT_NEEDED);
    minus_b = -minus_b;
    assign_r(neg_sum, minus_b, ROUND_UP);
  }
  else {
    assign_r(neg_sum, b, ROUND_UP);
  }

  // Approximate the homogeneous part of `sc_expr'.
  PPL_DIRTY_TEMP(N, coeff_i);
  PPL_DIRTY_TEMP(N, minus_coeff_i);
  PPL_DIRTY_TEMP(N, half);
  PPL_DIRTY_TEMP_COEFFICIENT(minus_sc_i);
  // Note: indices above `w' can be disregarded, as they all have
  // a zero coefficient in `sc_expr'.
  for (Row_iterator m_iter = m_begin, m_iter_end = m_begin + ((2 * w_id) + 2);
       m_iter != m_iter_end; ) {
    const dimension_type n_i = m_iter.index();
    const dimension_type id = n_i/2;
    Row_reference m_i = *m_iter;
    ++m_iter;
    Row_reference m_ci = *m_iter;
    ++m_iter;
    const Coefficient& sc_i = sc_expr.coefficient(Variable(id));
    const int sign_i = sgn(sc_i);
    if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                  || std::numeric_limits<coefficient_type_base>::is_bounded) {
      if ((sign_i != 0) && (neg_pinf_count <= 1)) {
        const N& double_up = (sign_i > 0) ? m_i[n_i + 1] : m_ci[n_i];
        if (!is_plus_infinity(double_up)) {
          div_2exp_assign_r(half, double_up, 1, ROUND_UP);
          if (half != 0) {
            if (sign_i < 0) {
              neg_assign(minus_sc_i, sc_i);
            }
            const Rounding_Dir dir
              = (std::numeric_limits<coefficient_type_base>::is_signed
                && half < 0) ? ROUND_DOWN : ROUND_UP;
            assign_r(coeff_i, (sign_i > 0) ? sc_i : minus_sc_i, dir);
            add_mul_assign_r(neg_sum, coeff_i, half, ROUND_UP);
          }
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
      continue;
    }
    if (sign_i > 0) {
      assign_r(coeff_i, sc_i, ROUND_UP);
      // Approximating `-sc_expr'.
      if (neg_pinf_count <= 1) {
        const N& double_up_approx_minus_i = m_i[n_i + 1];
        if (!is_plus_infinity(double_up_approx_minus_i)) {
          // Let half = double_up_approx_minus_i / 2.
          div_2exp_assign_r(half, double_up_approx_minus_i, 1, ROUND_UP);
          add_mul_assign_r(neg_sum, coeff_i, half, ROUND_UP);
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
    }
    else if (sign_i < 0) {
      neg_assign(minus_sc_i, sc_i);
      assign_r(minus_coeff_i, minus_sc_i, ROUND_UP);
      // Approximating `-sc_expr'.
      if (neg_pinf_count <= 1) {
        const N& double_up_approx_i = m_ci[n_i];
        if (!is_plus_infinity(double_up_approx_i)) {
          // Let half = double_up_approx_i / 2.
          div_2exp_assign_r(half, double_up_approx_i, 1, ROUND_UP);
          add_mul_assign_r(neg_sum, minus_coeff_i, half, ROUND_UP);
        }
        else {
          ++neg_pinf_count;
          neg_pinf_index = id;
        }
      }
    }
    else {
      // A zero coefficient contributes nothing to the lower approximation.
    }
  }

  // Apply the affine upper bound.
  generalized_affine_image(var,
                           LESS_OR_EQUAL,
                           ub_expr,
                           denominator);

  // Return immediately if no approximation could be computed.
  if (neg_pinf_count > 1) {
    return;
  }

  // In the following, strong closure will be definitely lost.
  reset_strongly_closed();

  // Exploit the lower approximation, if possible.
  if (neg_pinf_count <= 1) {
    // Compute quotient (if needed).
    if (sc_denom != 1) {
      // A negative upper numerator needs an upward denominator; a
      // nonnegative one needs a downward denominator. Unsigned profiles
      // convert the positive denominator directly.
      PPL_DIRTY_TEMP(N, down_sc_denom);
      if constexpr (std::numeric_limits<coefficient_type_base>::is_integer
                    && !std::numeric_limits<coefficient_type_base>::is_signed) {
        assign_r(down_sc_denom, sc_denom, ROUND_DOWN);
      }
      else if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                         || std::numeric_limits<coefficient_type_base>::is_bounded) {
        assign_r(down_sc_denom, sc_denom,
                 (neg_sum < 0) ? ROUND_UP : ROUND_DOWN);
      }
      else {
        assign_r(down_sc_denom, minus_sc_denom, ROUND_UP);
        neg_assign_r(down_sc_denom, down_sc_denom, ROUND_UP);
      }
      div_assign_r(neg_sum, neg_sum, down_sc_denom, ROUND_UP);
    }
    // Add the lower bound constraint, if meaningful.
    if (neg_pinf_count == 0) {
      // Infinite outward sums carry no finite bound for these deductions.
      if ((std::numeric_limits<coefficient_type_base>::is_exact
           && !std::numeric_limits<coefficient_type_base>::is_bounded)
          || !is_plus_infinity(neg_sum)) {
        // Add the constraint `v >= -neg_sum', i.e., `-v <= neg_sum'.
        PPL_DIRTY_TEMP(N, double_neg_sum);
        mul_2exp_assign_r(double_neg_sum, neg_sum, 1, ROUND_UP);
        matrix[n_var][n_var + 1] = double_neg_sum;
        // Deduce constraints of the form `-v +/- u', where `u != v'.
        deduce_minus_v_pm_u_bounds(var_id, w_id, sc_expr, sc_denom, neg_sum);
      }
    }
    else
      // Here `neg_pinf_count == 1'.
      if (neg_pinf_index != var_id) {
        const Coefficient& npi = sc_expr.coefficient(Variable(neg_pinf_index));
        if (npi == sc_denom) {
          // Add the constraint `v - neg_pinf_index >= -neg_sum',
          // i.e., `neg_pinf_index - v <= neg_sum'.
          if (neg_pinf_index < var_id) {
            matrix[n_var][2*neg_pinf_index] = neg_sum;
          }
          else {
            matrix[(2*neg_pinf_index) + 1][n_var + 1] = neg_sum;
          }
        }
        else {
          if (npi == minus_sc_denom) {
            // Add the constraint `v + neg_pinf_index >= -neg_sum',
            // i.e., `-neg_pinf_index - v <= neg_sum'.
            if (neg_pinf_index < var_id) {
              matrix[n_var][(2*neg_pinf_index) + 1] = neg_sum;
            }
            else {
              matrix[2*neg_pinf_index][n_var + 1] = neg_sum;
            }
          }
        }
      }
      else {
        // The sole unbounded contribution is the target variable, so no binary bound is obtained.
      }
  }

  PPL_ASSERT(OK());
}


template <typename T>
void
Octagonal_Shape<T>
::generalized_affine_preimage(const Variable var,
                              const Relation_Symbol relsym,
                              const Linear_Expression& expr,
                              Coefficient_traits::const_reference
                              denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)", "d == 0");
  }

  // Dimension-compatibility checks.
  // The dimension of `expr' should not be greater than the dimension
  // of `*this'.
  const dimension_type expr_space_dim = expr.space_dimension();
  if (space_dim < expr_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(v, r, e, d)",
                                 "e", expr);
  }

  // `var' should be one of the dimensions of the octagon.
  const dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("generalized_affine_preimage(v, r, e, d)",
                                 var_id + 1);
  }

  // The relation symbol cannot be a strict relation symbol.
  if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_preimage(v, r, e, d)",
                           "r is the disequality relation symbol");
  }

  if (relsym == EQUAL) {
    // The relation symbol is "=":
    // this is just an affine preimage computation.
    affine_preimage(var, expr, denominator);
    return;
  }

  if (affine_transfer_with_wider_bounds(
        expr, Linear_Expression::zero(), denominator,
        [&](auto& working) {
          working.generalized_affine_preimage(var, relsym, expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  if (marked_empty()) {
    return;
  }

  // Check whether the preimage of this affine relation can be easily
  // computed as the image of its inverse relation.
  const Coefficient& expr_v = expr.coefficient(var);
  if (expr_v != 0) {
    const Relation_Symbol reversed_relsym = (relsym == LESS_OR_EQUAL)
      ? GREATER_OR_EQUAL : LESS_OR_EQUAL;
    const Linear_Expression inverse
      = expr - (expr_v + denominator)*var;
    PPL_DIRTY_TEMP_COEFFICIENT(inverse_denom);
    neg_assign(inverse_denom, expr_v);
    const Relation_Symbol inverse_relsym
      = (sgn(denominator) == sgn(inverse_denom)) ? relsym : reversed_relsym;
    generalized_affine_image(var, inverse_relsym, inverse, inverse_denom);
    return;
  }

  // Here `var_coefficient == 0', so that the preimage cannot
  // be easily computed by inverting the affine relation.
  // Shrink the Octagonal_Shape by adding the constraint induced
  // by the affine relation.
  refine(var, relsym, expr, denominator);

  // If the shrunk OS is empty, its preimage is empty too; ...
  if (is_empty()) {
    return;
  }
  // ...  otherwise, since the relation was not invertible,
  // we just forget all constraints on `var'.
  forget_all_octagonal_constraints(var_id);
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>
::generalized_affine_preimage(const Linear_Expression& lhs,
                              const Relation_Symbol relsym,
                              const Linear_Expression& rhs) {
  // Dimension-compatibility checks.
  // The dimension of `lhs' should not be greater than the dimension
  // of `*this'.
  dimension_type lhs_space_dim = lhs.space_dimension();
  if (space_dim < lhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(e1, r, e2)",
                                 "e1", lhs);
  }

  // The dimension of `rhs' should not be greater than the dimension
  // of `*this'.
  const dimension_type rhs_space_dim = rhs.space_dimension();
  if (space_dim < rhs_space_dim) {
    throw_dimension_incompatible("generalized_affine_preimage(e1, r, e2)",
                                 "e2", rhs);
  }

  // Strict relation symbols are not admitted for octagons.
  if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
    throw_invalid_argument("generalized_affine_preimage(e1, r, e2)",
                           "r is a strict relation symbol");
  }
  // The relation symbol cannot be a disequality.
  if (relsym == NOT_EQUAL) {
    throw_invalid_argument("generalized_affine_preimage(e1, r, e2)",
                           "r is the disequality relation symbol");
  }
  if (affine_transfer_with_wider_bounds(
        lhs, rhs, Coefficient_one(),
        [&](auto& working) {
          working.generalized_affine_preimage(lhs, relsym, rhs);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty.
  if (marked_empty()) {
    return;
  }
  // Number of non-zero coefficients in `lhs': will be set to
  // 0, 1, or 2, the latter value meaning any value greater than 1.
  dimension_type t_lhs = 0;
  // Index of the last non-zero coefficient in `lhs', if any.
  dimension_type j_lhs = lhs.last_nonzero();

  if (j_lhs != 0) {
    ++t_lhs;
    if (!lhs.all_zeroes(1, j_lhs)) {
      ++t_lhs;
    }
    --j_lhs;
  }

  const Coefficient& b_lhs = lhs.inhomogeneous_term();

  // If all variables have a zero coefficient, then `lhs' is a constant:
  // in this case, preimage and image happen to be the same.
  if (t_lhs == 0) {
    generalized_affine_image(lhs, relsym, rhs);
    return;
  }

  else if (t_lhs == 1) {
    // Here `lhs == a_lhs * v + b_lhs'.
    // Independently from the form of `rhs', we can exploit the
    // method computing generalized affine preimages for a single variable.
    Variable v(j_lhs);
    // Compute a sign-corrected relation symbol.
    const Coefficient& denom = lhs.coefficient(v);
    Relation_Symbol new_relsym = relsym;
    if (denom < 0) {
      if (relsym == LESS_OR_EQUAL) {
        new_relsym = GREATER_OR_EQUAL;
      }
      else if (relsym == GREATER_OR_EQUAL) {
        new_relsym = LESS_OR_EQUAL;
      }
      else {
        // Equality is unchanged by negating both sides of the relation.
      }
    }
    Linear_Expression expr = rhs - b_lhs;
    generalized_affine_preimage(v, new_relsym, expr, denom);
  }

  else {
    // Here `lhs' is of the general form, having at least two variables.
    // Necessary old-state guards follow from the range of the new lhs.
    // Save these extrema before forgetting any of its coordinates.
    PPL_DIRTY_TEMP_COEFFICIENT(lower_n);
    PPL_DIRTY_TEMP_COEFFICIENT(lower_d);
    PPL_DIRTY_TEMP_COEFFICIENT(upper_n);
    PPL_DIRTY_TEMP_COEFFICIENT(upper_d);
    bool included = false;
    const bool lower_bounded = relsym != GREATER_OR_EQUAL
      && minimize(lhs, lower_n, lower_d, included);
    const bool upper_bounded = relsym != LESS_OR_EQUAL
      && maximize(lhs, upper_n, upper_d, included);
    // Compute the set of variables occurring in `lhs'.
    std::vector<Variable> lhs_vars;
    for (auto i = lhs.begin(), i_end = lhs.end();
          i != i_end; ++i) {
      lhs_vars.push_back(i.variable());
    }

    const dimension_type num_common_dims = std::min(lhs_space_dim, rhs_space_dim);
    if (!lhs.have_a_common_variable(rhs, Variable(0), Variable(num_common_dims))) {
      // `lhs' and `rhs' variables are disjoint.
      // Constrain the left hand side expression so that it is related to
      // the right hand side expression as dictated by `relsym'.
      switch (relsym) {
      case LESS_OR_EQUAL:
        refine_affine_guard(lhs <= rhs);
        break;
      case EQUAL:
        refine_affine_guard(lhs == rhs);
        break;
      case GREATER_OR_EQUAL:
        refine_affine_guard(lhs >= rhs);
        break;
      default:
        // We already dealt with the other cases.
        PPL_UNREACHABLE;
      }

      // Any image of an empty octagon is empty.
      if (is_empty()) {
        return;
      }
      // Existentially quantify all variables in the lhs.
      for (dimension_type i = lhs_vars.size(); i-- > 0; ) {
        dimension_type lhs_vars_i = lhs_vars[i].id();
        forget_all_octagonal_constraints(lhs_vars_i);
      }
    }
    else {
      // Some variables in `lhs' also occur in `rhs'.

      // To ease the computation, we add an additional dimension.
      const Variable new_var(space_dim);
      add_space_dimensions_and_embed(1);
      // Constrain the new dimension to be equal to `lhs'.
      // NOTE: calling affine_image() instead of refine_no_check()
      // ensures some approximation is tried even when the constraint
      // is not an octagonal difference.
      affine_image(new_var, lhs);
      // Existentially quantify all variables in the lhs.
      // NOTE: enforce strong closure for precision.
      strong_closure_assign();
      PPL_ASSERT(!marked_empty());
      for (dimension_type i = lhs_vars.size(); i-- > 0; ) {
        dimension_type lhs_vars_i = lhs_vars[i].id();
        forget_all_octagonal_constraints(lhs_vars_i);
      }
      // Constrain the new dimension so that it is related to
      // the left hand side as dictated by `relsym'.
      // Nonrepresentable relations also contribute native outward bounds.
      switch (relsym) {
      case LESS_OR_EQUAL:
        refine_affine_guard(new_var <= rhs);
        break;
      case EQUAL:
        refine_affine_guard(new_var == rhs);
        break;
      case GREATER_OR_EQUAL:
        refine_affine_guard(new_var >= rhs);
        break;
      default:
        // We already dealt with the other cases.
        PPL_UNREACHABLE;
      }
      // Remove the temporarily added dimension.
      remove_higher_space_dimensions(space_dim-1);
    }
    if (lower_bounded && !marked_empty()) {
      refine_affine_guard(lower_d * rhs >= lower_n);
    }
    if (upper_bounded && !marked_empty()) {
      refine_affine_guard(upper_d * rhs <= upper_n);
    }
  }
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::bounded_affine_preimage(const Variable var,
                                            const Linear_Expression& lb_expr,
                                            const Linear_Expression& ub_expr,
                                            Coefficient_traits::const_reference
                                            denominator) {
  // The denominator cannot be zero.
  if (denominator == 0) {
    throw_invalid_argument("bounded_affine_preimage(v, lb, ub, d)", "d == 0");
  }

  // `var' should be one of the dimensions of the octagon.
  const dimension_type var_id = var.id();
  if (space_dim < (var_id + 1)) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 var_id + 1);
  }

  // The dimension of `lb_expr' and `ub_expr' should not be
  // greater than the dimension of `*this'.
  const dimension_type lb_space_dim = lb_expr.space_dimension();
  if (space_dim < lb_space_dim) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 "lb", lb_expr);
  }
  const dimension_type ub_space_dim = ub_expr.space_dimension();
  if (space_dim < ub_space_dim) {
    throw_dimension_incompatible("bounded_affine_preimage(v, lb, ub, d)",
                                 "ub", ub_expr);
  }

  if (affine_transfer_with_wider_bounds(
        lb_expr, ub_expr, denominator,
        [&](auto& working) {
          working.bounded_affine_preimage(var, lb_expr, ub_expr, denominator);
        })) {
    return;
  }
  strong_closure_assign();
  // The image of an empty octagon is empty too.
  if (marked_empty()) {
    return;
  }

  if (ub_expr.coefficient(var) == 0) {
    refine(var, LESS_OR_EQUAL, ub_expr, denominator);
    generalized_affine_preimage(var, GREATER_OR_EQUAL,
                                lb_expr, denominator);
    return;
  }
  if (lb_expr.coefficient(var) == 0) {
    refine(var, GREATER_OR_EQUAL, lb_expr, denominator);
    generalized_affine_preimage(var, LESS_OR_EQUAL,
                                ub_expr, denominator);
    return;
  }

  const Coefficient& expr_v = lb_expr.coefficient(var);
  // Here `var' occurs in `lb_expr' and `ub_expr'.
  // To ease the computation, we add an additional dimension.
  const Variable new_var(space_dim);
  add_space_dimensions_and_embed(1);
  const Linear_Expression lb_inverse
    = lb_expr - (expr_v + denominator)*var;
  PPL_DIRTY_TEMP_COEFFICIENT(inverse_denom);
  neg_assign(inverse_denom, expr_v);
  affine_image(new_var, lb_inverse, inverse_denom);
  strong_closure_assign();
  PPL_ASSERT(!marked_empty());
  generalized_affine_preimage(var, LESS_OR_EQUAL,
                              ub_expr, denominator);
  if (sgn(denominator) == sgn(inverse_denom)) {
    refine_no_check(var >= new_var) ;
  }
  else {
    refine_no_check(var <= new_var);
  }
  // Remove the temporarily added dimension.
  remove_higher_space_dimensions(space_dim-1);
}

/*!
    @satisfies PPL-SPEC-001154
*/
template <typename T>
Constraint_System
Octagonal_Shape<T>::constraints() const {
  Constraint_System cs;
  cs.set_space_dimension(space_dim);

  if (space_dim == 0) {
    if (marked_empty()) {
      cs = Constraint_System::zero_dim_empty();
    }
    return cs;
  }

  if (marked_empty()) {
    cs.insert(Constraint::zero_dim_false());
    return cs;
  }

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;

  row_iterator m_begin = matrix.row_begin();
  row_iterator m_end = matrix.row_end();

  PPL_DIRTY_TEMP_COEFFICIENT(a);
  PPL_DIRTY_TEMP_COEFFICIENT(b);

  // Go through all the unary constraints in `matrix'.
  for (auto i_iter = m_begin; i_iter != m_end; ) {
    const dimension_type i = i_iter.index();
    const Variable x(i/2);
    const N& c_i_ii = (*i_iter)[i + 1];
    ++i_iter;
    const N& c_ii_i = (*i_iter)[i];
    ++i_iter;
    // Go through unary constraints.
    if (is_additive_inverse(c_i_ii, c_ii_i)) {
      // We have a unary equality constraint.
      numer_denom(c_ii_i, b, a);
      a *= 2;
      cs.insert(a*x == b);
    }
    else {
      // We have 0, 1 or 2 inequality constraints.
      if (!is_plus_infinity(c_i_ii)) {
        numer_denom(c_i_ii, b, a);
        a *= 2;
        cs.insert(-a*x <= b);
      }
      if (!is_plus_infinity(c_ii_i)) {
        numer_denom(c_ii_i, b, a);
        a *= 2;
        cs.insert(a*x <= b);
      }
    }
  }
  //  Go through all the binary constraints in `matrix'.
  for (auto i_iter = m_begin; i_iter != m_end; ) {
    const dimension_type i = i_iter.index();
    row_reference r_i = *i_iter;
    ++i_iter;
    row_reference r_ii = *i_iter;
    ++i_iter;
    const Variable y(i/2);
    for (dimension_type j = 0; j < i; j += 2) {
      const N& c_i_j = r_i[j];
      const N& c_ii_jj = r_ii[j + 1];
      const Variable x(j/2);
      if (is_additive_inverse(c_ii_jj, c_i_j)) {
        // We have an equality constraint of the form a*x - a*y = b.
        numer_denom(c_i_j, b, a);
        cs.insert(a*x - a*y == b);
      }
      else {
        // We have 0, 1 or 2 inequality constraints.
        if (!is_plus_infinity(c_i_j)) {
          numer_denom(c_i_j, b, a);
          cs.insert(a*x - a*y <= b);
        }
        if (!is_plus_infinity(c_ii_jj)) {
          numer_denom(c_ii_jj, b, a);
          cs.insert(a*y - a*x <= b);
        }
      }

      const N& c_ii_j = r_ii[j];
      const N& c_i_jj = r_i[j + 1];
      if (is_additive_inverse(c_i_jj, c_ii_j)) {
        // We have an equality constraint of the form a*x + a*y = b.
        numer_denom(c_ii_j, b, a);
        cs.insert(a*x + a*y == b);
      }
      else {
        // We have 0, 1 or 2 inequality constraints.
        if (!is_plus_infinity(c_i_jj)) {
          numer_denom(c_i_jj, b, a);
          cs.insert(-a*x - a*y <= b);
        }
        if (!is_plus_infinity(c_ii_j)) {
          numer_denom(c_ii_j, b, a);
          cs.insert(a*x + a*y <= b);
        }
      }
    }
  }
  return cs;
}

template <typename T>
void
Octagonal_Shape<T>::expand_space_dimension(Variable var, dimension_type m) {
  // `var' should be one of the dimensions of the vector space.
  const dimension_type var_id = var.id();
  if ((var_id + 1) > space_dim) {
    throw_dimension_incompatible("expand_space_dimension(v, m)", var_id + 1);
  }

  // The space dimension of the resulting octagon should not
  // overflow the maximum allowed space dimension.
  if (m > (max_space_dimension() - space_dim)) {
    throw std::length_error
      ("PPL::Octagonal_Shape::expand_space_dimension(v, m):\n"
       "adding m new space dimensions exceeds "
       "the maximum allowed space dimension.");
  }
  // Nothing to do, if no dimensions must be added.
  if (m == 0) {
    return;
  }
  // Keep track of the dimension before adding the new ones.
  const dimension_type old_num_rows = matrix.num_rows();

  // Add the required new dimensions.
  add_space_dimensions_and_embed(m);

  // For each constraints involving variable `var', we add a
  // similar constraint with the new variable substituted for
  // variable `var'.
  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  typedef typename OR_Matrix<N>::const_row_iterator Row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type Row_reference;

  const row_iterator m_begin = matrix.row_begin();
  const row_iterator m_end = matrix.row_end();
  const dimension_type n_var = 2*var_id;
  Row_iterator v_iter = m_begin + n_var;
  Row_reference m_v = *v_iter;
  Row_reference m_cv = *(v_iter + 1);

  for (auto i_iter = m_begin + old_num_rows; i_iter != m_end;
       i_iter += 2) {
    row_reference m_i = *i_iter;
    row_reference m_ci = *(i_iter + 1);
    const dimension_type i = i_iter.index();
    const dimension_type ci = i + 1;
    m_i[ci] = m_v[n_var + 1];
    m_ci[i] = m_cv[n_var];
    for (dimension_type j = 0; j < n_var; ++j) {
      m_i[j] = m_v[j];
      m_ci[j] = m_cv[j];
    }
    for (dimension_type j = n_var + 2; j < old_num_rows; ++j) {
      row_iterator j_iter = m_begin + j;
      row_reference m_cj = ((j % 2) != 0) ? *(j_iter-1) : *(j_iter + 1);
      m_i[j] = m_cj[n_var + 1];
      m_ci[j] = m_cj[n_var];
    }
  }
  // In general, adding a constraint does not preserve the strong closure
  // of the octagon.
  if (marked_strongly_closed()) {
    reset_strongly_closed();
  }
  PPL_ASSERT(OK());
}

template <typename T>
void
Octagonal_Shape<T>::fold_space_dimensions(const Variables_Set& vars,
                                          Variable dest) {
  // `dest' should be one of the dimensions of the octagon.
  if (dest.space_dimension() > space_dim) {
    throw_dimension_incompatible("fold_space_dimensions(vs, v)", "v", dest);
  }
  // The folding of no dimensions is a no-op.
  if (vars.empty()) {
    return;
  }
  // All variables in `vars' should be dimensions of the octagon.
  if (vars.space_dimension() > space_dim) {
    throw_dimension_incompatible("fold_space_dimensions(vs, v)",
                                 vars.space_dimension());
  }

  // Moreover, `dest.id()' should not occur in `vars'.
  if (vars.find(dest.id()) != vars.end()) {
    throw_invalid_argument("fold_space_dimensions(vs, v)",
                           "v should not occur in vs");
  }

  // Recompute the elements of the row and the column corresponding
  // to variable `dest' by taking the join of their value with the
  // value of the corresponding elements in the row and column of the
  // variable `vars'.
  typedef typename OR_Matrix<N>::row_iterator row_iterator;
  typedef typename OR_Matrix<N>::row_reference_type row_reference;

  const row_iterator m_begin = matrix.row_begin();

  strong_closure_assign();
  const dimension_type n_rows = matrix.num_rows();
  const dimension_type n_dest = 2*dest.id();
  row_iterator v_iter = m_begin + n_dest;
  row_reference m_v = *v_iter;
  row_reference m_cv = *(v_iter + 1);
  for (const dimension_type variable_id : std::as_const(vars)) {
    const dimension_type tbf_id = variable_id;
    const dimension_type tbf_var = 2*tbf_id;
    row_iterator tbf_iter = m_begin + tbf_var;
    row_reference m_tbf = *tbf_iter;
    row_reference m_ctbf = *(tbf_iter + 1);
    max_assign(m_v[n_dest + 1], m_tbf[tbf_var + 1]);
    max_assign(m_cv[n_dest], m_ctbf[tbf_var]);

    const dimension_type min_id = std::min(n_dest, tbf_var);
    const dimension_type max_id = std::max(n_dest, tbf_var);

    using namespace Implementation::Octagonal_Shapes;
    for (dimension_type j = 0; j < min_id; ++j) {
      const dimension_type cj = coherent_index(j);
      max_assign(m_v[j], m_tbf[j]);
      max_assign(m_cv[j], m_ctbf[j]);
      max_assign(m_cv[cj], m_ctbf[cj]);
      max_assign(m_v[cj], m_tbf[cj]);
    }
    for (dimension_type j = min_id + 2; j < max_id; ++j) {
      const dimension_type cj = coherent_index(j);
      row_iterator j_iter = m_begin + j;
      row_reference m_j = *j_iter;
      row_reference m_cj = ((j % 2) != 0) ? *(j_iter-1) : *(j_iter + 1);
      if (n_dest == min_id) {
        max_assign(m_cj[n_dest + 1], m_tbf[j]);
        max_assign(m_cj[n_dest], m_ctbf[j]);
        max_assign(m_j[n_dest], m_ctbf[cj]);
        max_assign(m_j[n_dest + 1], m_tbf[cj]);
      }
      else {
        max_assign(m_v[j], m_cj[tbf_var + 1]);
        max_assign(m_cv[j], m_cj[tbf_var]);
        max_assign(m_cv[cj], m_j[tbf_var]);
        max_assign(m_v[cj], m_j[tbf_var + 1]);
      }
    }
    for (dimension_type j = max_id + 2; j < n_rows; ++j) {
      row_iterator j_iter = m_begin + j;
      row_reference m_j = *j_iter;
      row_reference m_cj = ((j % 2) != 0) ? *(j_iter-1) : *(j_iter + 1);
      max_assign(m_cj[n_dest + 1], m_cj[tbf_var + 1]);
      max_assign(m_cj[n_dest], m_cj[tbf_var]);
      max_assign(m_j[n_dest], m_j[tbf_var]);
      max_assign(m_j[n_dest + 1], m_j[tbf_var + 1]);
    }
  }
  remove_space_dimensions(vars);
}

/*!
  @satisfies PPL-SPEC-001173
*/
template <typename T>
bool
Octagonal_Shape<T>::upper_bound_assign_if_exact(const Octagonal_Shape& y) {
  // Exact comparisons certify successful joins even with rounded bounds.

  // Declare a const reference to *this (to avoid accidental modifications).
  const Octagonal_Shape& x = *this;
  const dimension_type x_space_dim = x.space_dimension();

  if (x_space_dim != y.space_dimension()) {
    throw_dimension_incompatible("upper_bound_assign_if_exact(y)", y);
  }

  // The zero-dim case is trivial.
  if (x_space_dim == 0) {
    upper_bound_assign(y);
    return true;
  }
  // If `x' or `y' is (known to be) empty, the upper bound is exact.
  if (x.marked_empty()) {
    *this = y;
    return true;
  }
  else if (y.is_empty()) {
    return true;
  }
  else if (x.is_empty()) {
    *this = y;
    return true;
  }
  else {
    // Both octagons are nonempty; continue with the exactness test below.
  }

  // Here both `x' and `y' are known to be non-empty.
  PPL_ASSERT(x.marked_strongly_closed());
  PPL_ASSERT(y.marked_strongly_closed());
  // Pre-compute the upper bound of `x' and `y'.
  Octagonal_Shape<T> ub(x);
  ub.upper_bound_assign(y);

  // Compute redundancy information for x and y.
  Implementation::Octagonal_Shapes::Packed_Redundancy x_non_red;
  x.non_redundant_matrix_entries(x_non_red);
  Implementation::Octagonal_Shapes::Packed_Redundancy y_non_red;
  y.non_redundant_matrix_entries(y_non_red);

  PPL_DIRTY_TEMP(N, lhs);
  PPL_DIRTY_TEMP(N, lhs_copy);
  PPL_DIRTY_TEMP(N, rhs);
  PPL_DIRTY_TEMP(N, temp_zero);
  assign_r(temp_zero, 0, ROUND_NOT_NEEDED);

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;
  const dimension_type n_rows = x.matrix.num_rows();
  const row_iterator x_m_begin = x.matrix.row_begin();
  const row_iterator y_m_begin = y.matrix.row_begin();
  const row_iterator ub_m_begin = ub.matrix.row_begin();

  for (dimension_type i = n_rows; i-- > 0; ) {
    const auto x_non_red_i = x_non_red[i];
    using namespace Implementation::Octagonal_Shapes;
    const dimension_type ci = coherent_index(i);
    const dimension_type row_size_i = OR_Matrix<N>::row_size(i);
    row_reference x_i = *(x_m_begin + i);
    row_reference y_i = *(y_m_begin + i);
    row_reference ub_i = *(ub_m_begin + i);
    const N& ub_i_ci = ub_i[ci];
    for (dimension_type j = row_size_i; j-- > 0; ) {
      // Check redundancy of x_i_j.
      if (!x_non_red_i[j]) {
        continue;
      }
      const N& x_i_j = x_i[j];
      // Check 1st condition in BHZ09 theorem.
      if (x_i_j >= y_i[j]) {
        continue;
      }

      const dimension_type cj = coherent_index(j);
      const dimension_type row_size_cj = OR_Matrix<N>::row_size(cj);
      row_reference ub_cj = *(ub_m_begin + cj);
      const N& ub_cj_j = ub_cj[j];
      for (dimension_type k = 0; k < n_rows; ++k) {
        const auto y_non_red_k = y_non_red[k];
        const dimension_type ck = coherent_index(k);
        const dimension_type row_size_k = OR_Matrix<N>::row_size(k);
        row_reference x_k = *(x_m_begin + k);
        row_reference y_k = *(y_m_begin + k);
        row_reference ub_k = *(ub_m_begin + k);
        const N& ub_k_ck = ub_k[ck];
        // Be careful: for each index h, the diagonal element m[h][h]
        // is (by convention) +infty in our implementation; however,
        // BHZ09 theorem assumes that it is equal to 0.
        const N& ub_k_j
          = (k == j)
          ? temp_zero
          : ((j < row_size_k) ? ub_k[j] : ub_cj[ck]);
        const N& ub_i_ck
          = (i == ck)
          ? temp_zero
          : ((ck < row_size_i) ? ub_i[ck] : ub_k[ci]);

        for (dimension_type ell = row_size_k; ell-- > 0; ) {
          // Check redundancy of y_k_ell.
          if (!y_non_red_k[ell]) {
            continue;
          }
          const N& y_k_ell = y_k[ell];
          // Check 2nd condition in BHZ09 theorem.
          if (y_k_ell >= x_k[ell]) {
            continue;
          }
          const dimension_type cell = coherent_index(ell);
          row_reference ub_cell = *(ub_m_begin + cell);
          const N& ub_i_ell
            = (i == ell)
            ? temp_zero
            : ((ell < row_size_i) ? ub_i[ell] : ub_cell[ci]);
          const N& ub_cj_ell
            = (cj == ell)
            ? temp_zero
            : ((ell < row_size_cj) ? ub_cj[ell] : ub_cell[j]);
          if constexpr (std::numeric_limits<T>::is_bounded) {
            const N* const left_two[] = {&x_i_j, &y_k_ell};
            const N* const right_three[] = {&ub_i_ell, &ub_k_j};
            const bool lhs_exact
              = add_assign_r(lhs, x_i_j, y_k_ell, ROUND_UP) == V_EQ;
            // Check 3rd and 4th conditions in BHZ09 theorem.
            if (!Implementation::checked_sum_less<2, 2>
                (left_two, right_three, lhs, lhs_exact)) {
              continue;
            }
            const N* const right_four[] = {&ub_i_ck, &ub_cj_ell};
            if (!Implementation::checked_sum_less<2, 2>
                (left_two, right_four, lhs, lhs_exact)) {
              continue;
            }
            const N* const left_x[] = {&x_i_j, &y_k_ell, &x_i_j};
            const N* const right_five[] = {&ub_i_ell, &ub_i_ck, &ub_cj_j};
            const bool lhs_x_exact
              = (add_assign_r(lhs_copy, lhs, x_i_j, ROUND_UP) == V_EQ)
                && lhs_exact;
            // Check 5th and 6th conditions using the original addends.
            // -E> deliberate B.NOMAGICC :SUM_FIVE Both compared sums contain three addends.
            if (!Implementation::checked_sum_less<3, 3> // -E> L:SUM_FIVE
                (left_x, right_five, lhs_copy, lhs_x_exact)) {
              continue;
            }
            const N* const right_six[] = {&ub_k_j, &ub_cj_ell, &ub_i_ci};
            // -E> deliberate B.NOMAGICC :SUM_SIX Both compared sums contain three addends.
            if (!Implementation::checked_sum_less<3, 3> // -E> L:SUM_SIX
                (left_x, right_six, lhs_copy, lhs_x_exact)) {
              continue;
            }
            const N* const left_y[] = {&x_i_j, &y_k_ell, &y_k_ell};
            const N* const right_seven[] = {&ub_i_ell, &ub_cj_ell, &ub_k_ck};
            const bool lhs_y_exact
              = (add_assign_r(lhs_copy, lhs, y_k_ell, ROUND_UP) == V_EQ)
                && lhs_exact;
            // Check 7th and 8th conditions using the original addends.
            // -E> deliberate B.NOMAGICC :SUM_SEVEN Both compared sums contain three addends.
            if (!Implementation::checked_sum_less<3, 3> // -E> L:SUM_SEVEN
                (left_y, right_seven, lhs_copy, lhs_y_exact)) {
              continue;
            }
            const N* const right_eight[] = {&ub_k_j, &ub_i_ck, &ub_cell[ell]};
            // -E> deliberate B.NOMAGICC :SUM_EIGHT Both compared sums contain three addends.
            if (Implementation::checked_sum_less<3, 3> // -E> L:SUM_EIGHT
                (left_y, right_eight, lhs_copy, lhs_y_exact)) {
              return false;
            }
          }
          else {
            // Check 3rd condition in BHZ09 theorem.
            add_assign_r(lhs, x_i_j, y_k_ell, ROUND_UP);
            add_assign_r(rhs, ub_i_ell, ub_k_j, ROUND_UP);
            if (lhs >= rhs) {
              continue;
            }
            // Check 4th condition in BHZ09 theorem.
            add_assign_r(rhs, ub_i_ck, ub_cj_ell, ROUND_UP);
            if (lhs >= rhs) {
              continue;
            }
            // Check 5th condition in BHZ09 theorem.
            assign_r(lhs_copy, lhs, ROUND_NOT_NEEDED);
            add_assign_r(lhs, lhs_copy, x_i_j, ROUND_UP);
            add_assign_r(rhs, ub_i_ell, ub_i_ck, ROUND_UP);
            add_assign_r(rhs, rhs, ub_cj_j, ROUND_UP);
            if (lhs >= rhs) {
              continue;
            }
            // Check 6th condition in BHZ09 theorem.
            add_assign_r(rhs, ub_k_j, ub_cj_ell, ROUND_UP);
            add_assign_r(rhs, rhs, ub_i_ci, ROUND_UP);
            if (lhs >= rhs) {
              continue;
            }
            // Check 7th condition of BHZ09 theorem.
            add_assign_r(lhs, lhs_copy, y_k_ell, ROUND_UP);
            add_assign_r(rhs, ub_i_ell, ub_cj_ell, ROUND_UP);
            add_assign_r(rhs, rhs, ub_k_ck, ROUND_UP);
            if (lhs >= rhs) {
              continue;
            }
            // Check 8th (last) condition in BHZ09 theorem.
            add_assign_r(rhs, ub_k_j, ub_i_ck, ROUND_UP);
            add_assign_r(rhs, rhs, ub_cell[ell], ROUND_UP);
            if (lhs < rhs) {
              // All 8 conditions are satisfied:
              // upper bound is not exact.
              return false;
            }
          }
        }
      }
    }
  }

  // The upper bound of x and y is indeed exact.
  m_swap(ub);
  PPL_ASSERT(OK());
  return true;
}

/*!
  @satisfies PPL-SPEC-001174
*/
template <typename T>
bool
Octagonal_Shape<T>
::integer_upper_bound_assign_if_exact(const Octagonal_Shape& y) {
  static_assert(std::numeric_limits<T>::is_integer,
                "Octagonal_Shape<T>::"
                "integer_upper_bound_assign_if_exact(y):"
                " T in not an integer datatype.");
  // Declare a const reference to *this (to avoid accidental modifications).
  const Octagonal_Shape& x = *this;
  const dimension_type x_space_dim = x.space_dimension();

  if (x_space_dim != y.space_dimension()) {
    throw_dimension_incompatible("integer_upper_bound_assign_if_exact(y)", y);
  }
  // The zero-dim case is trivial.
  if (x_space_dim == 0) {
    upper_bound_assign(y);
    return true;
  }

  // If `x' or `y' is (known to) contain no integral point,
  // then the integer upper bound can be computed exactly by tight closure.
  if (x.marked_empty()) {
    *this = y;
    tight_closure_assign();
    return true;
  }
  else if (y.marked_empty()) {
    tight_closure_assign();
    return true;
  }
  else if (x.is_empty() || x.tight_coherence_would_make_empty()) {
    *this = y;
    tight_closure_assign();
    return true;
  }
  else if (y.is_empty() || y.tight_coherence_would_make_empty()) {
    tight_closure_assign();
    return true;
  }
  else {
    // Both octagons contain integral points; continue with the integer exactness test below.
  }

  // Here both `x' and `y' are known to be non-empty (and Z-consistent).
  PPL_ASSERT(x.marked_strongly_closed());
  PPL_ASSERT(y.marked_strongly_closed());
  // Pre-compute the integer upper bound of `x' and `y':
  // have to take copies, since tight closure might modify the rational shape.
  Octagonal_Shape<T> tx(x);
  tx.tight_closure_assign();
  Octagonal_Shape<T> ty(y);
  ty.tight_closure_assign();
  Octagonal_Shape<T> ub(tx);
  ub.upper_bound_assign(ty);

  // Compute redundancy information for tx and ty.
  // NOTE: there is no need to identify all redundancies, since this is
  // an optimization; hence we reuse the strong-reduction helper methods.
  Implementation::Octagonal_Shapes::Packed_Redundancy tx_non_red;
  tx.non_redundant_matrix_entries(tx_non_red);
  Implementation::Octagonal_Shapes::Packed_Redundancy ty_non_red;
  ty.non_redundant_matrix_entries(ty_non_red);

  PPL_DIRTY_TEMP(N, lhs_i_j);
  PPL_DIRTY_TEMP(N, lhs_k_ell);
  PPL_DIRTY_TEMP(N, lhs);
  PPL_DIRTY_TEMP(N, lhs_copy);
  PPL_DIRTY_TEMP(N, rhs);
  PPL_DIRTY_TEMP(N, temp_zero);
  assign_r(temp_zero, 0, ROUND_NOT_NEEDED);
  PPL_DIRTY_TEMP(N, temp_one);
  assign_r(temp_one, 1, ROUND_NOT_NEEDED);
  PPL_DIRTY_TEMP(N, temp_two);
  assign_r(temp_two, 2, ROUND_NOT_NEEDED);

  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;
  const dimension_type n_rows = tx.matrix.num_rows();
  const row_iterator tx_m_begin = tx.matrix.row_begin();
  const row_iterator ty_m_begin = ty.matrix.row_begin();
  const row_iterator ub_m_begin = ub.matrix.row_begin();

  for (dimension_type i = n_rows; i-- > 0; ) {
    const auto tx_non_red_i = tx_non_red[i];
    using namespace Implementation::Octagonal_Shapes;
    const dimension_type ci = coherent_index(i);
    const dimension_type row_size_i = OR_Matrix<N>::row_size(i);
    row_reference tx_i = *(tx_m_begin + i);
    row_reference ty_i = *(ty_m_begin + i);
    row_reference ub_i = *(ub_m_begin + i);
    const N& ub_i_ci = ub_i[ci];
    for (dimension_type j = row_size_i; j-- > 0; ) {
      // Check redundancy of tx_i_j.
      if (!tx_non_red_i[j]) {
        continue;
      }
      const N& tx_i_j = tx_i[j];
      const dimension_type cj = coherent_index(j);
      const N& eps_i_j = (i == cj) ? temp_two : temp_one;
      // Check condition 1a in BHZ09 Theorem 6.8.
      add_assign_r(lhs_i_j, tx_i_j, eps_i_j, ROUND_NOT_NEEDED);
      if (lhs_i_j > ty_i[j]) {
        continue;
      }
      const dimension_type row_size_cj = OR_Matrix<N>::row_size(cj);
      row_reference ub_cj = *(ub_m_begin + cj);
      const N& ub_cj_j = ub_cj[j];
      for (dimension_type k = 0; k < n_rows; ++k) {
        const auto ty_non_red_k = ty_non_red[k];
        const dimension_type ck = coherent_index(k);
        const dimension_type row_size_k = OR_Matrix<N>::row_size(k);
        row_reference tx_k = *(tx_m_begin + k);
        row_reference ty_k = *(ty_m_begin + k);
        row_reference ub_k = *(ub_m_begin + k);
        const N& ub_k_ck = ub_k[ck];
        // Be careful: for each index h, the diagonal element m[h][h]
        // is (by convention) +infty in our implementation; however,
        // BHZ09 theorem assumes that it is equal to 0.
        const N& ub_k_j
          = (k == j)
          ? temp_zero
          : ((j < row_size_k) ? ub_k[j] : ub_cj[ck]);
        const N& ub_i_ck
          = (i == ck)
          ? temp_zero
          : ((ck < row_size_i) ? ub_i[ck] : ub_k[ci]);

        for (dimension_type ell = row_size_k; ell-- > 0; ) {
          // Check redundancy of y_k_ell.
          if (!ty_non_red_k[ell]) {
            continue;
          }
          const N& ty_k_ell = ty_k[ell];
          const dimension_type cell = coherent_index(ell);
          const N& eps_k_ell = (k == cell) ? temp_two : temp_one;
          // Check condition 1b in BHZ09 Theorem 6.8.
          add_assign_r(lhs_k_ell, ty_k_ell, eps_k_ell, ROUND_NOT_NEEDED);
          if (lhs_k_ell > tx_k[ell]) {
            continue;
          }
          row_reference ub_cell = *(ub_m_begin + cell);
          const N& ub_i_ell
            = (i == ell)
            ? temp_zero
            : ((ell < row_size_i) ? ub_i[ell] : ub_cell[ci]);
          const N& ub_cj_ell
            = (cj == ell)
            ? temp_zero
            : ((ell < row_size_cj) ? ub_cj[ell] : ub_cell[j]);
          // Check condition 2a in BHZ09 Theorem 6.8.
          add_assign_r(lhs, lhs_i_j, lhs_k_ell, ROUND_NOT_NEEDED);
          add_assign_r(rhs, ub_i_ell, ub_k_j, ROUND_NOT_NEEDED);
          if (lhs > rhs) {
            continue;
          }
          // Check condition 2b in BHZ09 Theorem 6.8.
          add_assign_r(rhs, ub_i_ck, ub_cj_ell, ROUND_NOT_NEEDED);
          if (lhs > rhs) {
            continue;
          }
          // Check condition 3a in BHZ09 Theorem 6.8.
          assign_r(lhs_copy, lhs, ROUND_NOT_NEEDED);
          add_assign_r(lhs, lhs, lhs_i_j, ROUND_NOT_NEEDED);
          add_assign_r(rhs, ub_i_ell, ub_i_ck, ROUND_NOT_NEEDED);
          add_assign_r(rhs, rhs, ub_cj_j, ROUND_NOT_NEEDED);
          if (lhs > rhs) {
            continue;
          }
          // Check condition 3b in BHZ09 Theorem 6.8.
          add_assign_r(rhs, ub_k_j, ub_cj_ell, ROUND_NOT_NEEDED);
          add_assign_r(rhs, rhs, ub_i_ci, ROUND_NOT_NEEDED);
          if (lhs > rhs) {
            continue;
          }
          // Check condition 4a in BHZ09 Theorem 6.8.
          add_assign_r(lhs, lhs_copy, lhs_k_ell, ROUND_NOT_NEEDED);
          add_assign_r(rhs, ub_i_ell, ub_cj_ell, ROUND_NOT_NEEDED);
          add_assign_r(rhs, rhs, ub_k_ck, ROUND_NOT_NEEDED);
          if (lhs > rhs) {
            continue;
          }
          // Check condition 4b in BHZ09 Theorem 6.8.
          add_assign_r(rhs, ub_k_j, ub_i_ck, ROUND_NOT_NEEDED);
          add_assign_r(rhs, rhs, ub_cell[ell], ROUND_NOT_NEEDED);
          if (lhs <= rhs) {
            // All 8 conditions are satisfied:
            // integer upper bound is not exact.
            return false;
          }
        }
      }
    }
  }

  // The upper bound of x and y is indeed exact.
  m_swap(ub);
  PPL_ASSERT(OK());
  return true;
}
/*!
  @satisfies PPL-SPEC-001223 */
template <typename T>
void
Octagonal_Shape<T>::drop_some_non_integer_points(Complexity_Class) {
  if (std::numeric_limits<T>::is_integer) {
    return;
  }

  strong_closure_assign();
  if ((space_dim == 0) || marked_empty()) {
    return;
  }

  for (auto& element :
       std::ranges::subrange(matrix.element_begin(), matrix.element_end())) {
    drop_some_non_integer_points_helper(element);
  }

  // Unary constraints should have an even integer boundary.
  PPL_DIRTY_TEMP(N, temp_one);
  assign_r(temp_one, 1, ROUND_NOT_NEEDED);
  for (dimension_type i = 0; i < (2*space_dim); i += 2) {
    const dimension_type ci = i + 1;
    N& mat_i_ci = matrix[i][ci];
    if (!is_plus_infinity(mat_i_ci) && !is_even(mat_i_ci)) {
      sub_assign_r(mat_i_ci, mat_i_ci, temp_one, ROUND_UP);
      reset_strongly_closed();
    }
    N& mat_ci_i = matrix[ci][i];
    if (!is_plus_infinity(mat_ci_i) && !is_even(mat_ci_i)) {
      sub_assign_r(mat_ci_i, mat_ci_i, temp_one, ROUND_UP);
      reset_strongly_closed();
    }
  }

  PPL_ASSERT(OK());
}
/*!
  @satisfies PPL-SPEC-001224 */
template <typename T>
void
Octagonal_Shape<T>
::drop_some_non_integer_points(const Variables_Set& vars,
                               Complexity_Class) {
  // Dimension-compatibility check.
  const dimension_type min_space_dim = vars.space_dimension();
  if (space_dimension() < min_space_dim) {
    throw_dimension_incompatible("drop_some_non_integer_points(vs, cmpl)",
                                 min_space_dim);
  }

  if (std::numeric_limits<T>::is_integer || (min_space_dim == 0)) {
    return;
  }

  strong_closure_assign();
  if (marked_empty()) {
    return;
  }

  PPL_DIRTY_TEMP(N, temp_one);
  assign_r(temp_one, 1, ROUND_NOT_NEEDED);

  const Variables_Set::const_iterator v_begin = vars.begin();
  const Variables_Set::const_iterator v_end = vars.end();
  PPL_ASSERT(v_begin != v_end);
  typedef typename OR_Matrix<N>::row_reference_type row_reference;
  for (auto v_i = v_begin; v_i != v_end; ++v_i) {
    const dimension_type i = 2 * (*v_i);
    const dimension_type ci = i + 1;
    row_reference m_i = matrix[i];
    row_reference m_ci = matrix[ci];

    // Unary constraints: should be even integers.
    N& m_i_ci = m_i[ci];
    if (!is_plus_infinity(m_i_ci)) {
      drop_some_non_integer_points_helper(m_i_ci);
      if (!is_even(m_i_ci)) {
        sub_assign_r(m_i_ci, m_i_ci, temp_one, ROUND_UP);
        reset_strongly_closed();
      }
    }
    N& m_ci_i = m_ci[i];
    if (!is_plus_infinity(m_ci_i)) {
      drop_some_non_integer_points_helper(m_ci_i);
      if (!is_even(m_ci_i)) {
        sub_assign_r(m_ci_i, m_ci_i, temp_one, ROUND_UP);
        reset_strongly_closed();
      }
    }

    // Binary constraints (note: only consider j < i).
    for (const auto variable_j : std::ranges::subrange{v_begin, v_i}) {
      const dimension_type j = 2 * variable_j;
      const dimension_type cj = j + 1;
      drop_some_non_integer_points_helper(m_i[j]);
      drop_some_non_integer_points_helper(m_i[cj]);
      drop_some_non_integer_points_helper(m_ci[j]);
      drop_some_non_integer_points_helper(m_ci[cj]);
    }
  }
  PPL_ASSERT(OK());
}

/*!
  @satisfies PPL-SPEC-001240 */
template <typename T>
template <typename U>
void
Octagonal_Shape<T>
::export_interval_constraints(U& dest) const {
  if (space_dim > dest.space_dimension()) {
    throw std::invalid_argument(
               "Octagonal_Shape<T>::export_interval_constraints");
  }

  strong_closure_assign();

  if (marked_empty()) {
    dest.set_empty();
    return;
  }

  PPL_DIRTY_TEMP(N, lb);
  PPL_DIRTY_TEMP(N, ub);
  for (dimension_type i = space_dim; i-- > 0; ) {
    const dimension_type ii = 2*i;
    const dimension_type cii = ii + 1;

    // Set the upper bound.
    const auto upper_row = matrix[cii];
    const N& twice_ub = upper_row[ii];
    if (!is_plus_infinity(twice_ub)) {
      assign_r(ub, twice_ub, ROUND_NOT_NEEDED);
      div_2exp_assign_r(ub, ub, 1, ROUND_UP);
      // The destination contract takes the native coefficient type T.
      // Unwrap only after computing the outward-rounded bound.
      if (!dest.restrict_upper(i, ub.raw_value())) {
        return;
      }
    }

    // Set the lower bound.
    const auto lower_row = matrix[ii];
    const N& twice_lb = lower_row[cii];
    if (!is_plus_infinity(twice_lb)) {
      if constexpr (std::numeric_limits<T>::is_integer
                    && std::numeric_limits<T>::is_bounded
                    && !std::numeric_limits<T>::is_signed) {
        if (twice_lb != 0) {
          continue;
        }
      }
      assign_r(lb, twice_lb, ROUND_NOT_NEEDED);
      neg_assign_r(lb, lb, ROUND_NOT_NEEDED);
      div_2exp_assign_r(lb, lb, 1, ROUND_DOWN);
      // As for upper bounds, export the outward-rounded native value.
      if (!dest.restrict_lower(i, lb.raw_value())) {
        return;
      }
    }
  }

}

/*! \relates Parma_Polyhedra_Library::Octagonal_Shape
  @satisfies PPL-SPEC-001234 */
template <typename T>
std::ostream&
IO_Operators::operator<<(std::ostream& s, const Octagonal_Shape<T>& oct) {
  // Handle special cases first.
  if (oct.marked_empty()) {
    s << "false";
    return s;
  }
  if (oct.is_universe()) {
    s << "true";
    return s;
  }

  typedef typename Octagonal_Shape<T>::coefficient_type N;
  typedef typename OR_Matrix<N>::const_row_iterator row_iterator;
  typedef typename OR_Matrix<N>::const_row_reference_type row_reference;

  // Records whether or not we still have to print the first constraint.
  bool first = true;

  row_iterator m_begin = oct.matrix.row_begin();
  row_iterator m_end = oct.matrix.row_end();

  // Temporaries.
  PPL_DIRTY_TEMP(N, negation);
  PPL_DIRTY_TEMP(N, half);
  // Go through all the unary constraints.
  // (Note: loop iterator is incremented in the loop body.)
  for (auto i_iter = m_begin; i_iter != m_end; ) {
    const dimension_type i = i_iter.index();
    const Variable v_i(i/2);
    const N& c_i_ii = (*i_iter)[i + 1];
    ++i_iter;
    const N& c_ii_i = (*i_iter)[i];
    ++i_iter;
    // Check whether or not it is an equality constraint.
    if (is_additive_inverse(c_i_ii, c_ii_i)) {
      // It is an equality.
      PPL_ASSERT(!is_plus_infinity(c_i_ii) && !is_plus_infinity(c_ii_i));
      if (first) {
        first = false;
      }
      else {
        s << ", ";
      }
      // If the value bound can NOT be divided by 2 exactly,
      // then we output the constraint `2*v_i = bound'.
      if (Implementation::Octagonal_Shapes::exact_half_assign(half, c_ii_i)) {
        s << v_i << " = " << half;
      }
      else {
        s << "2*" << v_i << " = " << c_ii_i;
      }
    }
    else {
      // We will print unary non-strict inequalities, if any.
      if (!is_plus_infinity(c_i_ii)) {
        if (first) {
          first = false;
        }
        else {
          s << ", ";
        }
        if constexpr (std::numeric_limits<T>::is_integer
                      && std::numeric_limits<T>::is_bounded
                      && !std::numeric_limits<T>::is_signed) {
          s << "-2*" << v_i << " <= " << c_i_ii;
        }
        else {
          neg_assign_r(negation, c_i_ii, ROUND_NOT_NEEDED);
          // If the value bound can NOT be divided by 2 exactly,
          // then we output the constraint `2*v_i >= negation'.
          if (Implementation::Octagonal_Shapes::exact_half_assign(half, negation)) {
            s << v_i << " >= " << half;
          }
          else {
            s << "2*" << v_i << " >= " << negation;
          }
        }
      }
      if (!is_plus_infinity(c_ii_i)) {
        if (first) {
          first = false;
        }
        else {
          s << ", ";
        }
        // If the value bound can NOT be divided by 2 exactly,
        // then we output the constraint `2*v_i <= bound'.
        if (Implementation::Octagonal_Shapes::exact_half_assign(half, c_ii_i)) {
          s << v_i << " <= " << half;
        }
        else {
          s << "2*" << v_i << " <= " << c_ii_i;
        }
      }
    }
  }

  // Go through all the binary constraints.
  // (Note: loop iterator is incremented in the loop body.)
  for (auto i_iter = m_begin; i_iter != m_end; ) {
    const dimension_type i = i_iter.index();
    const Variable v_i(i/2);
    row_reference r_i = *i_iter;
    ++i_iter;
    row_reference r_ii = *i_iter;
    ++i_iter;

    for (dimension_type j = 0; j < i; j += 2) {
      const Variable v_j(j/2);
      // Print binary differences.
      const N& c_ii_jj = r_ii[j + 1];
      const N& c_i_j = r_i[j];
      // Check whether or not it is an equality constraint.
      if (is_additive_inverse(c_ii_jj, c_i_j)) {
        // It is an equality.
        PPL_ASSERT(!is_plus_infinity(c_i_j) && !is_plus_infinity(c_ii_jj));
        if (first) {
          first = false;
        }
        else {
          s << ", ";
        }
        if (sgn(c_i_j) >= 0) {
          s << v_j << " - " << v_i << " = " << c_i_j;
        }
        else {
          s << v_i << " - " << v_j << " = " << c_ii_jj;
        }
      }
      else {
        // We will print non-strict inequalities, if any.
        if (!is_plus_infinity(c_i_j)) {
          if (first) {
            first = false;
          }
          else {
            s << ", ";
          }
          if (sgn(c_i_j) >= 0) {
            s << v_j << " - " << v_i << " <= " << c_i_j;
          }
          else {
            neg_assign_r(negation, c_i_j, ROUND_DOWN);
            s << v_i << " - " << v_j << " >= " << negation;
          }
        }
        if (!is_plus_infinity(c_ii_jj)) {
          if (first) {
            first = false;
          }
          else {
            s << ", ";
          }
          if (sgn(c_ii_jj) >= 0) {
            s << v_i << " - " << v_j << " <= " << c_ii_jj;
          }
          else {
            neg_assign_r(negation, c_ii_jj, ROUND_DOWN);
            s << v_j << " - " << v_i << " >= " << negation;
          }
        }
      }
      // Print binary sums.
      const N& c_i_jj = r_i[j + 1];
      const N& c_ii_j = r_ii[j];
      // Check whether or not it is an equality constraint.
      if (is_additive_inverse(c_i_jj, c_ii_j)) {
        // It is an equality.
        PPL_ASSERT(!is_plus_infinity(c_i_jj) && !is_plus_infinity(c_ii_j));
        if (first) {
          first = false;
        }
        else {
          s << ", ";
        }
        s << v_j << " + " << v_i << " = " << c_ii_j;
      }
      else {
        // We will print non-strict inequalities, if any.
        if (!is_plus_infinity(c_i_jj)) {
          if (first) {
            first = false;
          }
          else {
            s << ", ";
          }
          if constexpr (std::numeric_limits<T>::is_integer
                        && std::numeric_limits<T>::is_bounded
                        && !std::numeric_limits<T>::is_signed) {
            s << "-" << v_j << " - " << v_i << " <= " << c_i_jj;
          }
          else {
            neg_assign_r(negation, c_i_jj, ROUND_DOWN);
            s << v_j << " + " << v_i << " >= " << negation;
          }
        }
        if (!is_plus_infinity(c_ii_j)) {
          if (first) {
            first = false;
          }
          else {
            s << ", ";
          }
          s << v_j << " + " << v_i << " <= " << c_ii_j;
        }
      }
    }
  }
  return s;
}

/*! \brief
  Writes the ambient dimension, status and packed matrix in reloadable form.

  Preserves the stored state without classifying latent emptiness or
  computing strong closure. The matching loader requires compatible record,
  scalar-format and profile conventions; human-readable output is a separate
  format.
*/
template <typename T>
void
Octagonal_Shape<T>::ascii_dump(std::ostream& s) const {
  s << "space_dim "
    << space_dim
    << "\n";
  status.ascii_dump(s);
  s << "\n";
  matrix.ascii_dump(s);
}

PPL_OUTPUT_TEMPLATE_DEFINITIONS(T, Octagonal_Shape<T>)

template <typename T>
bool
Octagonal_Shape<T>::ascii_load(std::istream& s) {
  std::string str;

  if (!(s >> str) || (str != "space_dim")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, space_dim)
      || (space_dim > max_space_dimension())) {
    return false;
  }

  if (!status.ascii_load(s)) {
    return false;
  }

  if (!matrix.ascii_load(s)) {
    return false;
  }

  if (matrix.space_dimension() != space_dim) {
    return false;
  }
  if (!marked_empty()) {
    for (dimension_type i = 0; i < 2*space_dim; ++i) {
      if (!is_plus_infinity(matrix[i][i])) {
        return false;
      }
    }
  }

  if constexpr (!std::numeric_limits<coefficient_type_base>::is_exact
                || std::numeric_limits<coefficient_type_base>::is_bounded) {
    if (marked_strongly_closed() && !marked_empty()) {
      // Older dumps can cache an approximate closure that missed emptiness.
      // Reset first so an allocation failure leaves a retryable state.
      reset_strongly_closed();
      check_rounded_feasibility();
      if (!marked_empty()) {
        set_strongly_closed();
      }
    }
  }

  return OK();
}

template <typename T>
memory_size_type
Octagonal_Shape<T>::external_memory_in_bytes() const {
  return matrix.external_memory_in_bytes();
}

template <typename T>
bool
Octagonal_Shape<T>::OK() const {
  // Check whether the matrix is well-formed.
  if (!matrix.OK()) {
    return false;
  }

  // Check whether the status information is legal.
  if (!status.OK()) {
    return false;
  }

  if (matrix.space_dimension() != space_dim) {
    return false;
  }

  // All empty octagons are OK.
  if (marked_empty()) {
    return true;
  }

  // 0-dim universe octagon is OK.
  if (space_dim == 0) {
    return true;
  }

  // MINUS_INFINITY cannot occur at all.
  for (auto i = matrix.row_begin(),
         matrix_row_end = matrix.row_end(); i != matrix_row_end; ++i) {
    typename OR_Matrix<N>::const_row_reference_type x_i = *i;
    for (dimension_type j = i.row_size(); j-- > 0; ) {
      if (is_minus_infinity(x_i[j])) {
#ifndef NDEBUG
        using namespace Parma_Polyhedra_Library::IO_Operators;
        std::cerr << "Octagonal_Shape::"
                  << "matrix[" << i.index() << "][" << j << "] = "
                  << x_i[j] << "!"
                  << std::endl;
#endif
        return false;
      }
    }
  }

  // On the main diagonal only PLUS_INFINITY can occur.
  for (auto i = matrix.row_begin(),
         m_end = matrix.row_end(); i != m_end; ++i) {
    typename OR_Matrix<N>::const_row_reference_type r = *i;
    const N& m_i_i = r[i.index()];
    if (!is_plus_infinity(m_i_i)) {
#ifndef NDEBUG
      const dimension_type j = i.index();
      using namespace Parma_Polyhedra_Library::IO_Operators;
      std::cerr << "Octagonal_Shape::matrix[" << j << "][" << j << "] = "
                << m_i_i << "!  (+inf was expected.)\n";
#endif
      return false;
    }
  }

  // The following tests might result in false alarms when using floating
  // point coefficients: they are only meaningful if the coefficient type
  // base is exact (since otherwise strong closure is approximated).
  if (std::numeric_limits<coefficient_type_base>::is_exact) {

    // Saturating closure need not be idempotent; retain the native
    // strong-coherence check below for bounded exact bases.
    if (!std::numeric_limits<coefficient_type_base>::is_bounded
        && marked_strongly_closed()) {
      Octagonal_Shape x = *this;
      x.reset_strongly_closed();
      x.strong_closure_assign();
      if (x.matrix != matrix) {
#ifndef NDEBUG
        std::cerr << "Octagonal_Shape is marked as strongly closed "
                  << "but it is not!\n";
#endif
        return false;
      }
    }

    // A closed octagon must be strong-coherent.
    if (marked_strongly_closed()) {
      if (!is_strong_coherent()) {
#ifndef NDEBUG
        std::cerr << "Octagonal_Shape is not strong-coherent!\n";
#endif
        return false;
      }
    }
  }

  // All checks passed.
  return true;
}


template <typename T>
void
Octagonal_Shape<T>
::throw_dimension_incompatible(const char* method,
                               const Octagonal_Shape& y) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", y->space_dimension() == " << y.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>
::throw_dimension_incompatible(const char* method,
                               dimension_type required_dim) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", required dimension == " << required_dim << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>::throw_dimension_incompatible(const char* method,
                                                 const Constraint& c) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", c->space_dimension == " << c.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>::throw_dimension_incompatible(const char* method,
                                                 const Congruence& cg) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", cg->space_dimension == " << cg.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>::throw_dimension_incompatible(const char* method,
                                                 const Generator& g) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", g->space_dimension == " << g.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>::throw_constraint_incompatible(const char* method) {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "the constraint is incompatible.";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>
::throw_dimension_incompatible(const char* method,
                               const char* le_name,
                               const Linear_Expression& le) const {
  // Report the affine-expression dimension mismatch using the octagonal method
  // name and the operand label supplied by the caller.
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", " << le_name << "->space_dimension() == "
    << le.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
template <typename C>
void
Octagonal_Shape<T>
::throw_dimension_incompatible(const char* method,
                               const char* lf_name,
                               const Linear_Form<C>& lf) const {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << "this->space_dimension() == " << space_dimension()
    << ", " << lf_name << "->space_dimension() == "
    << lf.space_dimension() << ".";
  throw std::invalid_argument(s.str());
}

template <typename T>
void
Octagonal_Shape<T>::throw_invalid_argument(const char* method,
                                           const char* reason) {
  std::ostringstream s;
  s << "PPL::Octagonal_Shape::" << method << ":\n"
    << reason << ".";
  throw std::invalid_argument(s.str());
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_OCTAGONAL_SHAPE_TEMPLATES_HH)
