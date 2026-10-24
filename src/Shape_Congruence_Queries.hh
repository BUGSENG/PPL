/* Exact feasibility and proper-congruence queries for difference graphs.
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

#ifndef PPL_Shape_Congruence_Queries_hh
#define PPL_Shape_Congruence_Queries_hh 1

#include "MIP_Problem_defs.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Temp_defs.hh"
#include "checked_mpq_inlines.hh"
#include <utility>
#include <vector>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Shape_Congruence_Queries {

inline Poly_Con_Relation
empty_relation() {
  return Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
}

inline Poly_Con_Relation
constant_relation(const Coefficient& value, const Coefficient& modulus) {
  return value % modulus == 0
    ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
    : Poly_Con_Relation::is_disjoint();
}

inline Poly_Con_Relation
bounded_relation(const Coefficient& min_numer, const Coefficient& min_denom,
                 const Coefficient& max_numer, const Coefficient& max_denom,
                 const Coefficient& modulus) {
  PPL_DIRTY_TEMP_COEFFICIENT(first);
  first = min_numer / min_denom;
  first -= first % modulus;
  if (first * min_denom < min_numer) {
    first += modulus;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(scaled);
  scaled = first * max_denom;
  if (scaled > max_numer) {
    return Poly_Con_Relation::is_disjoint();
  }
  if (scaled == max_numer && first * min_denom == min_numer) {
    return Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  }
  return Poly_Con_Relation::strictly_intersects();
}

/*! \brief Certifies feasibility of the supplied real difference graph.

  The getter supplies finite native edge bounds or positive infinity for an
  absent edge; diagonal entries denote zero-length paths. A native potential
  is accepted only when outward-directed subtraction proves every required
  difference satisfies its bound. A false result is inconclusive: rounding
  or overflow can prevent this sufficient certificate from succeeding.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156
*/
template <typename N, typename Get_Bound>
bool
has_feasible_potential(dimension_type size, const Get_Bound& get_bound) {
  std::vector<N> potential(size);
  bool origin = true;
  for (dimension_type j = 0; j < size; ++j) {
    assign_r(potential[j], 0, ROUND_NOT_NEEDED);
    for (dimension_type i = 0; i < size; ++i) {
      const N& bound = get_bound(i, j);
      if (bound < potential[j]) {
        potential[j] = bound;
        origin = false;
      }
    }
  }
  // Nonnegative bounds are all satisfied by the origin.
  if (origin) {
    return true;
  }
  PPL_DIRTY_TEMP(N, difference);
  for (dimension_type i = 0; i < size; ++i) {
    for (dimension_type j = 0; j < size; ++j) {
      const N& bound = get_bound(i, j);
      if (i == j || is_plus_infinity(bound)) {
        continue;
      }
      sub_assign_r(difference, potential[j], potential[i], ROUND_UP);
      if (difference > bound) {
        return false;
      }
    }
  }
  return true;
}

// The caller supplies a nonempty closed cache, strongly closed for octagons.
// Both native endpoints are exact when a feasible potential attains each.
// Rounded construction is only a candidate: its inequalities are certified.
template <bool octagonal, typename N, typename Get_Bound>
bool
cached_bounds_attained(dimension_type size, const Get_Bound& get_bound,
                       dimension_type from, dimension_type to) {
  std::vector<N> potential(size);
  PPL_DIRTY_TEMP(N, zero);
  PPL_DIRTY_TEMP(N, alpha);
  PPL_DIRTY_TEMP(N, candidate);
  PPL_DIRTY_TEMP(N, difference);
  assign_r(zero, 0, ROUND_NOT_NEEDED);
  const auto bound = [&](dimension_type i, dimension_type j) -> const N& {
    return i == j ? zero : get_bound(i, j);
  };
  const bool binary_octagonal = octagonal && to != (from ^ 1);
  for (unsigned direction = 0; direction < 2; ++direction) {
    if (is_plus_infinity(bound(from, to))) {
      return false;
    }
    if (binary_octagonal) {
      if (is_plus_infinity(bound(from, from ^ 1))) {
        assign_r(alpha, 0, ROUND_NOT_NEEDED);
      }
      else {
        sub_assign_r(alpha, bound(from, from ^ 1), bound(from, to), ROUND_UP);
        if (is_plus_infinity(alpha) || is_minus_infinity(alpha)) {
          return false;
        }
      }
    }
    for (dimension_type j = 0; j < size; ++j) {
      potential[j] = bound(from, j);
      if (binary_octagonal && !is_plus_infinity(bound(to ^ 1, j))) {
        add_assign_r(candidate, alpha, bound(to ^ 1, j), ROUND_UP);
        if (candidate < potential[j]) {
          potential[j] = candidate;
        }
      }
      if (is_plus_infinity(potential[j])
          || is_minus_infinity(potential[j])) {
        return false;
      }
    }
    // Exact unbounded integer octagons retain triangle inequalities after
    // upward-rounded strengthening. Each shifted row is therefore feasible,
    // as is their pointwise minimum. Other types still need certification.
    if constexpr (!octagonal || !std::numeric_limits<N>::is_exact
                  || std::numeric_limits<N>::is_bounded
                  || !std::numeric_limits<N>::is_integer) {
      for (dimension_type i = 0; i < size; ++i) {
        for (dimension_type j = 0; j < size; ++j) {
          const N& edge = bound(i, j);
          if (i == j || is_plus_infinity(edge)) {
            continue;
          }
          sub_assign_r(difference, potential[j], potential[i], ROUND_UP);
          if (difference > edge) {
            return false;
          }
        }
      }
    }
    if (binary_octagonal) {
      PPL_DIRTY_TEMP(mpq_class, endpoint);
      PPL_DIRTY_TEMP(mpq_class, term);
      assign_r(endpoint, potential[to], ROUND_NOT_NEEDED);
      assign_r(term, potential[to ^ 1], ROUND_NOT_NEEDED);
      endpoint -= term;
      assign_r(term, potential[from], ROUND_NOT_NEEDED);
      endpoint -= term;
      assign_r(term, potential[from ^ 1], ROUND_NOT_NEEDED);
      endpoint += term;
      endpoint /= 2;
      assign_r(term, bound(from, to), ROUND_NOT_NEEDED);
      if (endpoint != term) {
        return false;
      }
    }
    // For BD and unary octagonal queries, the row directly gives
    // potential[from]=0 and potential[to]=the cached bound.
    using std::swap;
    swap(from, to);
  }
  return true;
}

template <typename Shape>
Poly_Con_Relation
mip_relation(const Shape& shape, const Linear_Expression& expr,
             const Coefficient& modulus) {
  MIP_Problem problem(shape.space_dimension(), shape.constraints(),
                      expr, MINIMIZATION);
  MIP_Problem_Status result = problem.solve();
  if (result == UNFEASIBLE_MIP_PROBLEM) {
    return empty_relation();
  }
  if (result == UNBOUNDED_MIP_PROBLEM) {
    return Poly_Con_Relation::strictly_intersects();
  }
  PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
  problem.optimal_value(min_numer, min_denom);
  // Reuse the feasible basis when changing the optimization direction.
  problem.set_optimization_mode(MAXIMIZATION);
  result = problem.solve();
  if (result == UNBOUNDED_MIP_PROBLEM) {
    return Poly_Con_Relation::strictly_intersects();
  }
  PPL_ASSERT(result == OPTIMIZED_MIP_PROBLEM);
  PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
  problem.optimal_value(max_numer, max_denom);
  return bounded_relation(min_numer, min_denom, max_numer, max_denom, modulus);
}

// The getter reads the native matrix without copying it. Its diagonal is
// stored as +infinity and denotes zero-length paths. Bellman-Ford also checks
// components unrelated to the queried expression for negative cycles.
struct Exact_Feasibility {
  std::vector<mpq_class> potential;
  bool feasible;
};

/*! \brief Decides feasibility of the supplied real difference graph.

  Finite native bounds are converted exactly to rationals; positive-infinite
  and diagonal entries are ignored. Bellman-Ford relaxation starts from a
  super-source reaching every node, so a negative cycle in any component
  proves infeasibility. Otherwise, the returned potential satisfies all
  finite edges. This decision does not impose integer-coordinate feasibility.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156
*/
template <typename Get_Bound>
Exact_Feasibility
exact_feasible_potential(dimension_type size, const Get_Bound& get_bound) {
  Exact_Feasibility result = {std::vector<mpq_class>(size), false};
  std::vector<mpq_class>& potential = result.potential;
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  const auto get_edge = [&](dimension_type i, dimension_type j) {
    if (i == j || is_plus_infinity(get_bound(i, j))) {
      return false;
    }
    assign_r(weight, get_bound(i, j), ROUND_NOT_NEEDED);
    return true;
  };
  bool changed = false;
  for (dimension_type pass = 0; pass < size; ++pass) {
    changed = false;
    for (dimension_type i = 0; i < size; ++i) {
      for (dimension_type j = 0; j < size; ++j) {
        if (!get_edge(i, j)) {
          continue;
        }
        candidate = potential[i] + weight;
        if (candidate < potential[j]) {
          potential[j] = candidate;
          changed = true;
        }
      }
    }
    if (!changed) {
      break;
    }
  }
  // Starting with zero potentials adds a super-source reaching every node.
  // An improvement on the size-th full pass proves a negative cycle.
  result.feasible = !changed;
  return result;
}

template <bool octagonal, typename Get_Bound>
Poly_Con_Relation
graph_relation(dimension_type size, const Get_Bound& get_bound,
               dimension_type num_vars, dimension_type from, dimension_type to,
               const Coefficient& magnitude, const Coefficient& constant,
               const Coefficient& modulus) {
  Exact_Feasibility feasibility = exact_feasible_potential(size, get_bound);
  if (!feasibility.feasible) {
    return empty_relation();
  }
  const std::vector<mpq_class>& potential = feasibility.potential;
  if (num_vars == 0) {
    return constant_relation(constant, modulus);
  }

  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  const auto get_edge = [&](dimension_type i, dimension_type j) {
    if (i == j || is_plus_infinity(get_bound(i, j))) {
      return false;
    }
    assign_r(weight, get_bound(i, j), ROUND_NOT_NEEDED);
    return true;
  };

  struct Distances {
    std::vector<mpq_class> value;
    std::vector<bool> reached;
  };
  const auto shortest_paths = [&](dimension_type source) -> Distances {
    Distances row;
    row.value.resize(size);
    row.reached.assign(size, false);
    std::vector<mpq_class> key(size);
    std::vector<bool> settled(size, false);
    row.reached[source] = true;
    key[source] = -potential[source];
    for (dimension_type step = 0; step < size; ++step) {
      dimension_type best = size;
      for (dimension_type v = 0; v < size; ++v) {
        if (row.reached[v] && !settled[v]
            && (best == size || key[v] < key[best])) {
          best = v;
        }
      }
      if (best == size) {
        break;
      }
      settled[best] = true;
      for (dimension_type target = 0; target < size; ++target) {
        if (settled[target] || !get_edge(best, target)) {
          continue;
        }
        candidate = row.value[best] + weight;
        if (!row.reached[target] || candidate < row.value[target]) {
          row.reached[target] = true;
          row.value[target] = candidate;
          // Feasible potentials make reduced edge weights nonnegative.
          // key=d-h orders them without reweighting every visited edge.
          key[target] = candidate - potential[target];
        }
      }
    }
    return row;
  };
  std::vector<dimension_type> sources;
  std::vector<Distances> rows;
  const dimension_type max_sources = octagonal ? 4 : 2;
  sources.reserve(max_sources);
  rows.reserve(max_sources);
  const auto row_index = [&](dimension_type source) {
    for (dimension_type k = 0; k < sources.size(); ++k) {
      if (sources[k] == source) {
        return k;
      }
    }
    PPL_ASSERT(sources.size() < max_sources);
    sources.push_back(source);
    rows.push_back(shortest_paths(source));
    return static_cast<dimension_type>(sources.size() - 1);
  };
  const auto upper_bound = [&](dimension_type i, dimension_type j,
                               mpq_class& out) {
    const dimension_type direct_index = row_index(i);
    const dimension_type other_index = octagonal ? row_index(j ^ 1) : 0;
    const Distances& direct = rows[direct_index];
    bool finite = direct.reached[j];
    if (finite) {
      out = direct.value[j];
    }
    if (octagonal) {
      const Distances& other = rows[other_index];
      if (direct.reached[i ^ 1] && other.reached[j]) {
        PPL_DIRTY_TEMP(mpq_class, half);
        half = (direct.value[i ^ 1] + other.value[j]) / 2;
        if (!finite || half < out) {
          out = half;
        }
        finite = true;
      }
    }
    return finite;
  };
  // Exact octagonal bounds are min(d(i,j), (d(i,ci)+d(cj,j))/2).
  // Both directions need at most the four sources i,j,ci,cj (two if unary).
  // Thus storage is O(size), Bellman-Ford is O(size^3) in the worst case,
  // and each of the at most four Dijkstra traversals is O(size^2).
  PPL_DIRTY_TEMP(mpq_class, lower);
  PPL_DIRTY_TEMP(mpq_class, upper);
  if (!upper_bound(from, to, upper) || !upper_bound(to, from, lower)) {
    return Poly_Con_Relation::strictly_intersects();
  }
  PPL_DIRTY_TEMP(mpq_class, factor);
  assign_r(factor, magnitude, ROUND_NOT_NEEDED);
  upper *= factor;
  factor = -factor;
  lower *= factor;
  if (octagonal && num_vars == 1) {
    upper /= 2;
    lower /= 2;
  }
  assign_r(factor, constant, ROUND_NOT_NEEDED);
  upper += factor;
  lower += factor;
  PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
  PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
  numer_denom(lower, min_numer, min_denom);
  numer_denom(upper, max_numer, max_denom);
  return bounded_relation(min_numer, min_denom, max_numer, max_denom, modulus);
}

} // namespace Shape_Congruence_Queries

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_Shape_Congruence_Queries_hh)
