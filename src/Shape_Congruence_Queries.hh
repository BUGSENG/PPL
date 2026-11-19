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
site: https://bugseng.com/ppl . */

#ifndef PPL_SHAPE_CONGRUENCE_QUERIES_HH
#define PPL_SHAPE_CONGRUENCE_QUERIES_HH 1

#include "MIP_Problem_defs.hh"
#include "Poly_Con_Relation_defs.hh"
#include "Temp_defs.hh"
#include "checked_mpq_inlines.hh"
#include <utility>
#include <vector>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Shape_Congruence_Queries {

/*!
  @satisfies PPL-SPEC-001068
    @satisfies PPL-SPEC-001158 */
inline Poly_Con_Relation
empty_relation() {
  return Poly_Con_Relation::is_disjoint() &&
         Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
}

/*!
  @satisfies PPL-SPEC-001068
    @satisfies PPL-SPEC-001158 */
inline Poly_Con_Relation
constant_relation(const Coefficient& value, const Coefficient& modulus) {
  return (value % modulus == 0) ? (Poly_Con_Relation::is_included() &&
                                  Poly_Con_Relation::saturates())
                              : Poly_Con_Relation::is_disjoint();
}

/*! \brief
  Classifies a nonempty closed rational interval against a positive modulus
  lattice.

  Require positive endpoint denominators, ordered endpoints and a strictly
  positive modulus. Find the first multiple of the modulus not below the
  lower endpoint. Return disjoint if it exceeds the upper endpoint, included
  and saturating only for a singleton lattice value, and strictly
  intersecting otherwise. All quotient, remainder and cross-product steps
  must be representable.

  @satisfies PPL-SPEC-001158
  @satisfies PPL-SPEC-001068

  \param min_numer
  Receives the numerator of the lower extremum.
  \param min_denom
  Receives the denominator of the lower extremum.
  \param max_numer
  Receives the numerator of the upper extremum.
  \param max_denom
  Receives the denominator of the upper extremum.
  \param modulus
  The modulus defining the congruence or residue class.
  \return
  The relation flags established between the operands.
*/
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
  if ((scaled == max_numer) && (first * min_denom == min_numer)) {
    return Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  }
  return Poly_Con_Relation::strictly_intersects();
}

/*! \brief Classifies a finite native interval with the existing endpoint policy.
    @satisfies PPL-SPEC-001650

    N has exact, unbounded base arithmetic. The stored lower bound bounds
    the negated variable expression. Halving is requested only for an
    octagonal unary expression and must be exact in this fast path.
    The magnitude is positive and both stored bounds are finite.

  \param expr
  The linear expression operand.
  \param magnitude
  The nonnegative magnitude of the value.
  \param neg_lower
  The negation of the lower bound.
  \param upper
  The upper bound.
  \param modulus
  The modulus defining the congruence or residue class.
  \return
  The relation flags established between the operands.
*/
template <bool Halve, typename N>
Poly_Con_Relation
native_interval_relation(const Linear_Expression& expr,
                         const Coefficient& magnitude,
                         const N& neg_lower, const N& upper,
                         const Coefficient& modulus) {
  PPL_DIRTY_TEMP(N, coefficient);
  assign_r(coefficient, magnitude, ROUND_UP);
  PPL_DIRTY_TEMP(N, value);
  PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
  PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
  const auto endpoint = [&](const N& bound, const bool maximize,
                            Coefficient& numer, Coefficient& denom) {
    // Compute the lower extremum through the negated affine expression, so both
    // extremum paths can use upward rounding before the final sign conversion.
    if (maximize) {
      assign_r(value, expr.inhomogeneous_term(), ROUND_UP);
    }
    else {
      PPL_DIRTY_TEMP_COEFFICIENT(negative_constant);
      neg_assign(negative_constant, expr.inhomogeneous_term());
      assign_r(value, negative_constant, ROUND_UP);
    }
    if constexpr (Halve) {
      PPL_DIRTY_TEMP(N, half_bound);
      div_2exp_assign_r(half_bound, bound, 1, ROUND_UP);
      add_mul_assign_r(value, coefficient, half_bound, ROUND_UP);
    }
    else {
      add_mul_assign_r(value, coefficient, bound, ROUND_UP);
    }
    numer_denom(value, numer, denom);
    if (!maximize) {
      neg_assign(numer);
    }
  };
  endpoint(neg_lower, false, min_numer, min_denom);
  endpoint(upper, true, max_numer, max_denom);
  return bounded_relation(min_numer, min_denom, max_numer, max_denom, modulus);
}

/*! \brief Certifies feasibility of the supplied real difference graph.

  The getter supplies finite native edge bounds or positive infinity for an
  absent edge; diagonal entries denote zero-length paths. A native potential
  is accepted only when outward-directed subtraction proves every required
  difference satisfies its bound. A false result is inconclusive: rounding
  or overflow can prevent this sufficient certificate from succeeding.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156

  \param size
  The number of elements.
  \param get_bound
  The callable supplying the bound for a selected pair of indices.
  \return
  \c true if the object has feasible potential; \c false otherwise.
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
      if ((i == j) || is_plus_infinity(bound)) {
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

/*! \brief
  Certifies attainment of both finite cached bounds by feasible potentials.

  Require a nonempty closed difference cache, strongly closed for octagons.
  Build one candidate potential for each bound direction and certify its
  finite edge inequalities unless exact unbounded integer octagonal
  arithmetic already establishes them. Binary octagonal candidates must also
  attain the corresponding signed real endpoint exactly. False is
  inconclusive; rounded candidate construction alone proves neither
  infeasibility nor unattainability.

  @satisfies PPL-SPEC-001068
  @satisfies PPL-SPEC-001158

  \param size
  The number of elements.
  \param get_bound
  The callable supplying the bound for a selected pair of indices.
  \param from
  The source value to convert or copy.
  \param to
  The destination value, updated by the operation.
  \return
  \c true if both cached finite bounds are attained by feasible potentials;
  \c false otherwise.
*/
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
    return (i == j) ? zero : get_bound(i, j);
  };
  const bool binary_octagonal = octagonal && (to != (from ^ 1));
  for (unsigned direction = 0; direction < 2; ++direction) {
    if (is_plus_infinity(bound(from, to))) {
      return false;
    }
    if (binary_octagonal) {
      if (is_plus_infinity(bound(from, from ^ 1))) {
        assign_r(alpha, 0, ROUND_NOT_NEEDED);
      } else {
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
      if (is_plus_infinity(potential[j]) || is_minus_infinity(potential[j])) {
        return false;
      }
    }
    // Exact unbounded integer octagons retain triangle inequalities after
    // upward-rounded strengthening. Each shifted row is therefore feasible,
    // as is their pointwise minimum. Other types still need certification.
    if constexpr (!octagonal || !std::numeric_limits<N>::is_exact ||
                  std::numeric_limits<N>::is_bounded ||
                  !std::numeric_limits<N>::is_integer) {
      for (dimension_type i = 0; i < size; ++i) {
        for (dimension_type j = 0; j < size; ++j) {
          const N& edge = bound(i, j);
          if ((i == j) || is_plus_infinity(edge)) {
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

/*! \brief
  Classifies a congruence from exact affine extrema over the shape
  constraints.

  Construct a real linear optimization problem without integer-coordinate
  restrictions. Infeasibility yields the simultaneous empty-set flags. A
  one-sided unbounded affine image strictly intersects a positive modulus
  lattice; otherwise minimize and maximize, reusing the feasible basis, and
  classify the closed rational endpoint interval. Require a positive modulus
  and the shape/solver coefficient prerequisites.

  @satisfies PPL-SPEC-001158
  @satisfies PPL-SPEC-001068

  \param shape
  The shape whose constraints are queried.
  \param expr
  The linear expression operand.
  \param modulus
  The modulus defining the congruence or residue class.
  \return
  The relation flags established between the operands.
*/
template <typename Shape>
Poly_Con_Relation
mip_relation(const Shape& shape, const Linear_Expression& expr,
             const Coefficient& modulus) {
  MIP_Problem problem(shape.space_dimension(), shape.constraints(), expr,
                      MINIMIZATION);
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
  return bounded_relation(min_numer, min_denom, max_numer, max_denom,
                          modulus);
}

// The getter reads the native matrix without copying it. Its diagonal is
// stored as +infinity and denotes zero-length paths. Bellman-Ford also checks
// components unrelated to the queried expression for negative cycles.
/*!
  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156
  @satisfies PPL-SPEC-001157
*/
struct Exact_Feasibility {
  std::vector<mpq_class> potential;
  bool feasible;
};

/*! \brief Relaxes an exact zero-initialized potential using borrowed scratch.

  \param size       Number of graph nodes.
  \param get_bound  Getter for native finite bounds or positive infinity.
  \param potential Zero-initialized exact vector with size entries.
  \param weight     Exclusive rational scratch for converted edge weights.
  \param candidate  Distinct exclusive rational scratch for path sums.
  \return Whether the graph is feasible; on true potential is feasible.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156
  @satisfies PPL-SPEC-001157
*/
template <typename Get_Bound>
bool
relax_exact_feasible_potential(dimension_type size,
                               const Get_Bound& get_bound,
                               std::vector<mpq_class>& potential,
                               mpq_class& weight, mpq_class& candidate) {
  const auto get_edge = [&](dimension_type i, dimension_type j) {
    if ((i == j) || is_plus_infinity(get_bound(i, j))) {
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
  return !changed;
}

/*! \brief Decides feasibility of the supplied real difference graph.

  Finite native bounds are converted exactly to rationals; positive-infinite
  and diagonal entries are ignored. Bellman-Ford relaxation starts from a
  super-source reaching every node, so a negative cycle in any component
  proves infeasibility. Otherwise, the returned potential satisfies all
  finite edges. This decision does not impose integer-coordinate feasibility.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001156

  \param size
  The number of elements.
  \param get_bound
  The callable supplying the bound for a selected pair of indices.
  \return
  The exact graph-feasibility classification and, when feasible, its
  potential.
*/
template <typename Get_Bound>
Exact_Feasibility
exact_feasible_potential(dimension_type size, const Get_Bound& get_bound) {
  Exact_Feasibility result = {std::vector<mpq_class>(size), false};
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  result.feasible = relax_exact_feasible_potential(
    size, get_bound, result.potential, weight, candidate);
  return result;
}

/*! \brief Decides exact graph feasibility without acquiring scratch holders.

  \param size       Number of graph nodes.
  \param get_bound  Getter for native finite bounds or positive infinity.
  \param weight     Exclusive rational scratch for converted edge weights.
  \param candidate  Distinct exclusive rational scratch for path sums.
  \return Feasibility and, when feasible, an exact potential.

  @satisfies PPL-SPEC-001157
*/
template <typename Get_Bound>
Exact_Feasibility
exact_feasible_potential(dimension_type size, const Get_Bound& get_bound,
                         mpq_class& weight, mpq_class& candidate) {
  Exact_Feasibility result = {std::vector<mpq_class>(size), false};
  result.feasible = relax_exact_feasible_potential(
    size, get_bound, result.potential, weight, candidate);
  return result;
}

/*! \brief Finds a finite-edge path using reusable caller workspace.

  \param size       Number of graph nodes.
  \param get_bound  Getter for native edge bounds.
  \param source     The starting node, smaller than size.
  \param target     The requested destination, smaller than size.
  \param reached    Caller-owned flags, assigned once and reused on each call.
  \param pending    Caller-owned node queue, cleared while retaining capacity.
  \return Whether target is reachable from source by finite difference edges.

  Discovery of target returns immediately. On false, reached contains every
  node reachable from source; callers may inspect these flags before another
  traversal resets them. Only finiteness is inspected: no bound arithmetic
  or GMP conversion is required. Dense traversal takes O(size^2) inspections
  and O(size) space. A second same-sized traversal reuses both vector buffers.

  @satisfies PPL-SPEC-001160
*/
template <typename Get_Bound>
bool
finite_reachability(dimension_type size, const Get_Bound& get_bound,
                    dimension_type source, dimension_type target,
                    std::vector<bool>& reached,
                    std::vector<dimension_type>& pending) {
  reached.assign(size, false);
  pending.clear();
  pending.reserve(size);
  reached[source] = true;
  if (source == target) {
    return true;
  }
  pending.push_back(source);
  for (dimension_type next = 0; next < pending.size(); ++next) {
    const dimension_type from = pending[next];
    for (dimension_type to = 0; to < size; ++to) {
      if (!reached[to] && !is_plus_infinity(get_bound(from, to))) {
        reached[to] = true;
        if (to == target) {
          return true;
        }
        pending.push_back(to);
      }
    }
  }
  return false;
}

/*!
  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001157
  @satisfies PPL-SPEC-001166
*/
struct Exact_Distances {
  std::vector<mpq_class> value;
  std::vector<bool> reached;
};

/*! \brief Computes one exact shortest-path row from a feasible graph.

  \param size       Number of graph nodes.
  \param get_bound  Getter for native bounds; positive infinity omits an edge.
  \param potential A feasible exact potential for every finite edge.
  \param source     The source node, smaller than size.
  \param weight     Exclusive rational scratch, leased by the whole query.
  \param candidate  Distinct exclusive rational scratch for relaxations.
  \return Exact distances and separate reachability flags.

  Reduced weights are nonnegative, so dense Dijkstra needs O(size^2) exact
  arithmetic operations and O(size) auxiliary storage. Native bounds are read
  without constructing a rational matrix.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001157
  @satisfies PPL-SPEC-001166
*/
template <typename Get_Bound>
Exact_Distances
exact_shortest_paths(dimension_type size, const Get_Bound& get_bound,
                     const std::vector<mpq_class>& potential,
                     dimension_type source, mpq_class& weight,
                     mpq_class& candidate) {
  const auto get_edge = [&](dimension_type i, dimension_type j) {
    if ((i == j) || is_plus_infinity(get_bound(i, j))) {
      return false;
    }
    assign_r(weight, get_bound(i, j), ROUND_NOT_NEEDED);
    return true;
  };
  Exact_Distances row;
  row.value.resize(size);
  row.reached.assign(size, false);
  std::vector<mpq_class> key(size);
  std::vector<bool> settled(size, false);
  row.reached[source] = true;
  key[source] = -potential[source];
  for (dimension_type step = 0; step < size; ++step) {
    dimension_type best = size;
    for (dimension_type v = 0; v < size; ++v) {
      if (row.reached[v] && !settled[v] &&
          ((best == size) || (key[v] < key[best]))) {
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
      if (!row.reached[target] || (candidate < row.value[target])) {
        row.reached[target] = true;
        row.value[target] = candidate;
        // Feasible potentials make reduced edge weights nonnegative.
        // key=d-h orders them without reweighting every visited edge.
        key[target] = candidate - potential[target];
      }
    }
  }
  return row;
}

/*! \brief Exports an already certified feasible potential exactly.

  \param analysis Successful native-or-exact feasible-potential analysis.
  \return Exact potential values, taking ownership of existing exact storage
          when native certification needed exact arithmetic.

  A certified native potential needs one exact conversion per node. An exact
  potential is moved without copying its rational entries.

  @satisfies PPL-SPEC-001066
  @satisfies PPL-SPEC-001166
*/
template <typename Analysis>
std::vector<mpq_class>
exact_potential_from_analysis(Analysis& analysis) {
  if (!analysis.native_potential) {
    return std::move(analysis.exact_potential);
  }
  std::vector<mpq_class> potential(analysis.potential.size());
  for (dimension_type i = 0; i < potential.size(); ++i) {
    assign_r(potential[i], analysis.potential[i], ROUND_NOT_NEEDED);
  }
  return potential;
}

/*! \brief Completes a difference-graph containment test at its first failure.

  \param size           Common number of graph nodes.
  \param outer_bound    Getter for the containing graph's native bounds.
  \param inner_bound    Getter for the contained graph's native bounds.
  \param make_potential Lazily supplies the inner graph's exact potential.
  \param first_row      First row not proved by native comparisons.
  \param first_column   First cell not proved in that row.
  \return Whether every inner valuation satisfies every outer bound.

  Both shapes have been closed and certified nonempty. Cells preceding the
  supplied cell in descending matrix order have already proved containment.
  They are not scanned again. Only a row needing exact implication is built;
  a single row and one pair of rational scratch holders are live per query.

  @satisfies PPL-SPEC-001066
*/
template <typename Get_Outer, typename Get_Inner, typename Get_Potential>
bool
graph_contains_from(dimension_type size, const Get_Outer& outer_bound,
                    const Get_Inner& inner_bound,
                    const Get_Potential& make_potential,
                    dimension_type first_row, dimension_type first_column) {
  const std::vector<mpq_class> potential = make_potential();
  PPL_DIRTY_TEMP(mpq_class, bound);
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  for (dimension_type i = first_row + 1; i-- > 0;) {
    Exact_Distances paths;
    bool have_paths = false;
    const dimension_type columns = (i == first_row) ? (first_column + 1) : size;
    for (dimension_type j = columns; j-- > 0;) {
      if ((i == j) || !(outer_bound(i, j) < inner_bound(i, j))) {
        continue;
      }
      if (!have_paths) {
        paths = exact_shortest_paths(size, inner_bound, potential, i, weight,
                                     candidate);
        have_paths = true;
      }
      if (!paths.reached[j]) {
        return false;
      }
      assign_r(bound, outer_bound(i, j), ROUND_NOT_NEEDED);
      if (paths.value[j] > bound) {
        return false;
      }
    }
  }
  return true;
}

/*! \brief Completes semantic equality at the first unequal native cell.

  \param size             Common number of graph nodes.
  \param x_bound          Getter for the first closed, nonempty graph.
  \param y_bound          Getter for the second closed, nonempty graph.
  \param make_x_potential Lazily supplies an exact potential for x.
  \param make_y_potential Lazily supplies an exact potential for y.
  \param first_row        First row with an unequal native cell.
  \param first_column     First unequal cell in that row.
  \return Whether both real difference graphs denote the same set.

  Equal native cells prove both implications immediately. A differing cell
  needs only the direction with the weaker stored bound; exact potentials
  and rows are computed on demand. Already equal matrix prefixes are not
  scanned again. Two potentials and at most one row per graph are retained.

  @satisfies PPL-SPEC-001066
*/
template <typename Get_X, typename Get_Y, typename Get_X_Potential,
          typename Get_Y_Potential>
bool
graph_equal_from(dimension_type size, const Get_X& x_bound,
                 const Get_Y& y_bound,
                 const Get_X_Potential& make_x_potential,
                 const Get_Y_Potential& make_y_potential,
                 dimension_type first_row, dimension_type first_column) {
  std::vector<mpq_class> x_potential;
  std::vector<mpq_class> y_potential;
  bool have_x_potential = false;
  bool have_y_potential = false;
  PPL_DIRTY_TEMP(mpq_class, bound);
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  for (dimension_type i = first_row + 1; i-- > 0;) {
    Exact_Distances x_paths;
    Exact_Distances y_paths;
    bool have_x_paths = false;
    bool have_y_paths = false;
    const dimension_type columns = (i == first_row) ? (first_column + 1) : size;
    for (dimension_type j = columns; j-- > 0;) {
      if (x_bound(i, j) == y_bound(i, j)) {
        continue;
      }
      if (x_bound(i, j) < y_bound(i, j)) {
        if (!have_y_potential) {
          y_potential = make_y_potential();
          have_y_potential = true;
        }
        if (!have_y_paths) {
          y_paths = exact_shortest_paths(size, y_bound, y_potential, i,
                                         weight, candidate);
          have_y_paths = true;
        }
        if (!y_paths.reached[j]) {
          return false;
        }
        assign_r(bound, x_bound(i, j), ROUND_NOT_NEEDED);
        if (y_paths.value[j] > bound) {
          return false;
        }
      } else {
        if (!have_x_potential) {
          x_potential = make_x_potential();
          have_x_potential = true;
        }
        if (!have_x_paths) {
          x_paths = exact_shortest_paths(size, x_bound, x_potential, i,
                                         weight, candidate);
          have_x_paths = true;
        }
        if (!x_paths.reached[j]) {
          return false;
        }
        assign_r(bound, y_bound(i, j), ROUND_NOT_NEEDED);
        if (x_paths.value[j] > bound) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! \brief Classifies exact affine endpoints of a real difference graph.

  \tparam stop_at_unbounded Return through relate as soon as an end is
  unbounded.
  \param size       Graph dimension.
  \param get_bound  Getter for coherent native bounds.
  \param potential Feasible exact potential for the native graph.
  \param num_vars   One or two objective variables.
  \param from       Start node for the positive objective direction.
  \param to         End node for the positive objective direction.
  \param magnitude  Nonnegative objective scale.
  \param constant   Objective's additive constant.
  \param relate     Classifies exact endpoints, using null for unbounded ends.
  \param weight     Exclusive scratch for edge weights.
  \param candidate  Distinct scratch for path sums and later half-sums.
  \param lower      Distinct scratch for the lower endpoint.
  \param upper      Distinct scratch for the upper endpoint.
  \param scaling    Distinct scaling scratch, unused and null when stopping at
  an unbounded end.
  \return The empty-set relation or the endpoint classifier's exact flags.

  The supplied potential certifies feasibility. With stop_at_unbounded, an
  unbounded first direction returns before evaluating the second. Scaling
  scratch is then acquired only after both finite endpoints are found.
  Octagonal strong bounds include the exact
  half-sum alternative, so stored integral carriers retain real half-integral
  endpoints. At most four shortest-path rows are retained: O(size) space and
  O(size^3) rational operations in the worst case.

  @satisfies PPL-SPEC-001157
*/
template <bool octagonal, bool stop_at_unbounded = false, typename Get_Bound,
          typename Relate>
Poly_Con_Relation
graph_endpoint_relation_from_potential(
  dimension_type size, const Get_Bound& get_bound,
  const std::vector<mpq_class>& potential, dimension_type num_vars,
  dimension_type from, dimension_type to, const Coefficient& magnitude,
  const Coefficient& constant, const Relate& relate, mpq_class& weight,
  mpq_class& candidate, mpq_class& lower, mpq_class& upper,
  mpq_class* scaling) {
  std::vector<dimension_type> sources;
  std::vector<Exact_Distances> rows;
  // Octagonal queries may start at either objective node or its coherent mate.
  const dimension_type max_sources = octagonal ? (2 * 2) : 2;
  sources.reserve(max_sources);
  rows.reserve(max_sources);
  const auto row_index = [&](dimension_type source) {
    // Reuse an exact shortest-path row already computed for this source, or
    // append one row to the bounded query cache.
    for (dimension_type k = 0; k < sources.size(); ++k) {
      if (sources[k] == source) {
        return k;
      }
    }
    PPL_ASSERT(sources.size() < max_sources);
    sources.push_back(source);
    rows.push_back(exact_shortest_paths(size, get_bound, potential, source,
                                        weight, candidate));
    return static_cast<dimension_type>(sources.size() - 1);
  };
  const auto upper_bound = [&](dimension_type i, dimension_type j,
                               mpq_class& out) {
    const dimension_type direct_index = row_index(i);
    const dimension_type other_index = octagonal ? row_index(j ^ 1) : 0;
    const Exact_Distances& direct = rows[direct_index];
    bool finite = direct.reached[j];
    if (finite) {
      out = direct.value[j];
    }
    if (octagonal) {
      const Exact_Distances& other = rows[other_index];
      if (direct.reached[i ^ 1] && other.reached[j]) {
        // Dijkstra has finished using candidate before this half-sum.
        candidate = (direct.value[i ^ 1] + other.value[j]) / 2;
        if (!finite || (candidate < out)) {
          out = candidate;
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
  const bool upper_finite = upper_bound(from, to, upper);
  if constexpr (stop_at_unbounded) {
    if (!upper_finite) {
      return relate(nullptr, nullptr);
    }
  }
  const bool lower_finite = upper_bound(to, from, lower);
  if constexpr (stop_at_unbounded) {
    if (!lower_finite) {
      return relate(nullptr, nullptr);
    }
  }
  if constexpr (stop_at_unbounded) {
    PPL_DIRTY_TEMP(mpq_class, factor);
    assign_r(factor, magnitude, ROUND_NOT_NEEDED);
    upper *= factor;
    factor = -factor;
    lower *= factor;
    if (octagonal && (num_vars == 1)) {
      upper /= 2;
      lower /= 2;
    }
    assign_r(factor, constant, ROUND_NOT_NEEDED);
    upper += factor;
    lower += factor;
  } else {
    mpq_class& factor = *scaling;
    assign_r(factor, magnitude, ROUND_NOT_NEEDED);
    if (upper_finite) {
      upper *= factor;
      if (octagonal && (num_vars == 1)) {
        upper /= 2;
      }
    }
    if (lower_finite) {
      lower *= -factor;
      if (octagonal && (num_vars == 1)) {
        lower /= 2;
      }
    }
    assign_r(factor, constant, ROUND_NOT_NEEDED);
    if (upper_finite) {
      upper += factor;
    }
    if (lower_finite) {
      lower += factor;
    }
  }
  return relate(lower_finite ? &lower : nullptr,
                upper_finite ? &upper : nullptr);
}

/*! \brief Classifies graph endpoints with query-owned exact scratch.

  \param size       Graph dimension.
  \param get_bound  Getter for coherent native bounds.
  \param num_vars   Zero, one or two objective variables.
  \param from       Start node for the positive objective direction.
  \param to         End node for the positive objective direction.
  \param magnitude  Nonnegative objective scale.
  \param constant   Objective's additive constant.
  \param relate     Endpoint classifier; null denotes an unbounded end.
  \return The exact graph relation.

  Feasibility and constant-objective exits precede scratch acquisition.
  Proper congruence calls stop at the first unbounded endpoint, before the
  fifth scratch holder is acquired. Shortest-path rows and half-sums reuse
  the query scratch instead of leasing further temporaries.

  @satisfies PPL-SPEC-001068
  @satisfies PPL-SPEC-001158
*/
template <bool octagonal, bool stop_at_unbounded = false, typename Get_Bound,
          typename Relate>
Poly_Con_Relation
graph_endpoint_relation(dimension_type size, const Get_Bound& get_bound,
                        dimension_type num_vars, dimension_type from,
                        dimension_type to, const Coefficient& magnitude,
                        const Coefficient& constant, const Relate& relate) {
  Exact_Feasibility feasibility = exact_feasible_potential(size, get_bound);
  if (!feasibility.feasible) {
    return empty_relation();
  }
  if (num_vars == 0) {
#if (PPL_COEFFICIENT_BITS == 64) && (PPL_SIZEOF_LONG >= 8)
    const mpq_class value(static_cast<long>(constant));
#elif PPL_COEFFICIENT_BITS == 64
    mpq_class value;
    assign_r(value, constant, ROUND_NOT_NEEDED);
#else
    const mpq_class value(constant);
#endif
    return relate(&value, &value);
  }
  PPL_DIRTY_TEMP(mpq_class, weight);
  PPL_DIRTY_TEMP(mpq_class, candidate);
  PPL_DIRTY_TEMP(mpq_class, lower);
  PPL_DIRTY_TEMP(mpq_class, upper);
  if constexpr (stop_at_unbounded) {
    return graph_endpoint_relation_from_potential<octagonal, true>(
      size, get_bound, feasibility.potential, num_vars, from, to, magnitude,
      constant, relate, weight, candidate, lower, upper, nullptr);
  } else {
    PPL_DIRTY_TEMP(mpq_class, factor);
    return graph_endpoint_relation_from_potential<octagonal, false>(
      size, get_bound, feasibility.potential, num_vars, from, to, magnitude,
      constant, relate, weight, candidate, lower, upper, &factor);
  }
}

/*! \brief Classifies graph endpoints with five exclusive caller scratch
  values.

  \param size       Graph dimension.
  \param get_bound  Getter for coherent native bounds.
  \param num_vars   Zero, one or two objective variables.
  \param from       Positive-direction source node.
  \param to         Positive-direction target node.
  \param magnitude  Nonnegative objective scale.
  \param constant   Objective's additive constant.
  \param relate     Endpoint classifier; null denotes an unbounded end.
  \param weight     Scratch for edge weights.
  \param candidate  Scratch for path sums and, afterwards, half-sums.
  \param lower      Scratch for the lower endpoint.
  \param upper      Scratch for the upper endpoint.
  \param factor     Scratch for affine scaling.
  \return The exact graph relation without acquiring scratch holders.

  All five scratch values must be distinct. Feasibility and shortest paths
  share the same borrowed pair; no temporary pool lease is introduced.

  @satisfies PPL-SPEC-001157
*/
template <bool octagonal, bool stop_at_unbounded = false, typename Get_Bound,
          typename Relate>
Poly_Con_Relation
graph_endpoint_relation(dimension_type size, const Get_Bound& get_bound,
                        dimension_type num_vars, dimension_type from,
                        dimension_type to, const Coefficient& magnitude,
                        const Coefficient& constant, const Relate& relate,
                        mpq_class& weight, mpq_class& candidate,
                        mpq_class& lower, mpq_class& upper,
                        mpq_class& factor) {
  Exact_Feasibility feasibility =
    exact_feasible_potential(size, get_bound, weight, candidate);
  if (!feasibility.feasible) {
    return empty_relation();
  }
  if (num_vars == 0) {
    assign_r(lower, constant, ROUND_NOT_NEEDED);
    return relate(&lower, &lower);
  }
  return graph_endpoint_relation_from_potential<octagonal, stop_at_unbounded>(
    size, get_bound, feasibility.potential, num_vars, from, to, magnitude,
    constant, relate, weight, candidate, lower, upper, &factor);
}

/*! \brief Classifies a proper congruence from exact graph extrema.

  \param size       Number of graph nodes.
  \param get_bound  Getter for finite native bounds or positive infinity.
  \param num_vars   Zero, one or two objective variables.
  \param from       Positive-direction source node.
  \param to         Positive-direction target node.
  \param magnitude  Nonnegative objective scale.
  \param constant   Affine additive constant.
  \param modulus    Strictly positive congruence modulus.
  \return The exact relation to the proper congruence.

  A nonempty unbounded real affine image intersects and excludes congruent
  values. Finite attained endpoints use the existing rational classifier.

  @satisfies PPL-SPEC-001068
  @satisfies PPL-SPEC-001158
*/
template <bool octagonal, typename Get_Bound>
Poly_Con_Relation
graph_relation(dimension_type size, const Get_Bound& get_bound,
               dimension_type num_vars, dimension_type from,
               dimension_type to, const Coefficient& magnitude,
               const Coefficient& constant, const Coefficient& modulus) {
  const auto relate = [&](const mpq_class* lower, const mpq_class* upper) {
    if (!lower || !upper) {
      return Poly_Con_Relation::strictly_intersects();
    }
    PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
    PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
    PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
    PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
    numer_denom(*lower, min_numer, min_denom);
    numer_denom(*upper, max_numer, max_denom);
    return bounded_relation(min_numer, min_denom, max_numer, max_denom,
                            modulus);
  };
  return graph_endpoint_relation<octagonal, true>(
    size, get_bound, num_vars, from, to, magnitude, constant, relate);
}

/*! \brief Classifies a linear constraint from exact closed-set endpoints.

  \param lower     Exact minimum, or null if unbounded below.
  \param upper     Exact maximum, or null if unbounded above.
  \param equality  Whether the constraint is an equality to zero.
  \param strict    Whether the inequality excludes zero.
  \return Complete disjoint, included, saturation or intersection flags.

  The affine expression is the constraint's nonnegative side. Finite extrema
  of a nonempty closed difference shape are attained. Empty shapes must be
  handled before this classifier is called.

  @satisfies PPL-SPEC-001157
*/
inline Poly_Con_Relation
constraint_endpoint_relation(const mpq_class* lower, const mpq_class* upper,
                             bool equality, bool strict) {
  if (lower && upper && (*lower == 0) && (*upper == 0)) {
    return Poly_Con_Relation::saturates() &&
           (strict ? Poly_Con_Relation::is_disjoint()
                   : Poly_Con_Relation::is_included());
  }
  if (equality) {
    return ((lower && (*lower > 0)) || (upper && (*upper < 0)))
             ? Poly_Con_Relation::is_disjoint()
             : Poly_Con_Relation::strictly_intersects();
  }
  if (lower && (strict ? (*lower > 0) : (*lower >= 0))) {
    return Poly_Con_Relation::is_included();
  }
  if (upper && (strict ? (*upper <= 0) : (*upper < 0))) {
    return Poly_Con_Relation::is_disjoint();
  }
  return Poly_Con_Relation::strictly_intersects();
}

/*! \brief Refines cached integer octagonal extrema before classification.

  \param get_bound     Getter for an exactly triangle-closed native cache.
  \param from          Source of the normalized negative affine side.
  \param to            Target of the normalized negative affine side.
  \param threshold     Already computed normalized constraint threshold.
  \param upper_finite  Whether upper holds the exact native direct bound.
  \param lower_finite  Whether lower holds the opposite native direct bound.
  \param upper         Borrowed direct bound, overwritten by affine minimum.
  \param lower         Borrowed opposite bound, overwritten by affine maximum.
  \param first         Distinct exclusive rational scratch.
  \param second        Distinct exclusive rational scratch.
  \param equality      Whether the constraint is an equality to zero.
  \param strict        Whether the inequality excludes zero.
  \return The exact relation over real-valued coordinates.

  Exact unbounded integer arithmetic preserves triangle closure: taking the
  ceiling of exact strong bounds preserves each triangle inequality. Native
  rows already are exact shortest-path rows. Refine their direct bounds with
  (d(i,ci)+d(cj,j))/2 without integer rounding. Classification uses threshold
  minus the normalized negative affine side, a positive multiple of the
  constraint expression, including its doubled unary encoding. Existing
  direct-bound conversions and threshold arithmetic are reused. A constant
  number of rational operations and four borrowed scratch values suffice;
  no path vector, potential or additional temporary holder is constructed.

  @satisfies PPL-SPEC-001157
*/
template <typename Get_Bound>
Poly_Con_Relation
cached_integer_octagonal_constraint_relation(
  const Get_Bound& get_bound, dimension_type from, dimension_type to,
  const mpq_class& threshold, bool upper_finite, bool lower_finite,
  mpq_class& upper, mpq_class& lower, mpq_class& first, mpq_class& second,
  bool equality, bool strict) {
  const auto refine_endpoint = [&](dimension_type i, dimension_type j,
                                   bool finite, mpq_class& out) {
    const auto& left = get_bound(i, i ^ 1);
    const auto& right = get_bound(j ^ 1, j);
    if (!is_plus_infinity(left) && !is_plus_infinity(right)) {
      assign_r(first, left, ROUND_NOT_NEEDED);
      assign_r(second, right, ROUND_NOT_NEEDED);
      first += second;
      first /= 2;
      if (!finite || (first < out)) {
        out = first;
      }
      finite = true;
    }
    return finite;
  };
  upper_finite = refine_endpoint(from, to, upper_finite, upper);
  lower_finite = refine_endpoint(to, from, lower_finite, lower);
  if (upper_finite) {
    upper = threshold - upper;
  }
  if (lower_finite) {
    lower += threshold;
  }
  return constraint_endpoint_relation(upper_finite ? &upper : nullptr,
                                      lower_finite ? &lower : nullptr,
                                      equality, strict);
}

} // namespace Shape_Congruence_Queries

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_SHAPE_CONGRUENCE_QUERIES_HH)
