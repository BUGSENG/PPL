/* Finite-bound certificates and exact query fallbacks.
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

#include "ppl_test.hh"
#include "Shape_Congruence_Queries.hh"
#include <cmath>
#include <limits>
#include <vector>

namespace {

namespace Q = Implementation::Shape_Congruence_Queries;

/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001650
*/
template <typename T>
struct Cache {
  using Number = Checked_Number<T, WRD_Extended_Number_Policy>;
  dimension_type size;
  std::vector<Number> values;

  /*!
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158
  */
  explicit Cache(dimension_type n) : size(n), values(n * n) {
    for (auto& x : values) {
      assign_r(x, PLUS_INFINITY, ROUND_IGNORE);
    }
  }

  /*!
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158
  */
  const Number&
  operator()(dimension_type i, dimension_type j) const {
    return values[i * size + j];
  }

  /*!
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158
  */
  void
  set(dimension_type i, dimension_type j, const T& v) {
    assign_r(values[i * size + j], v, ROUND_NOT_NEEDED);
  }
};

/*! @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158 */
bool
unbounded_endpoints_have_no_attained_finite_certificate() {
  using N = Cache<mpq_class>::Number;
  Cache<mpq_class> graph(4);
  // The unconstrained real image has no attained infinite endpoints.
  return !Q::cached_bounds_attained<false, N>(4, graph, 0, 1) &&
         !Q::cached_bounds_attained<true, N>(4, graph, 0, 2) &&
         Q::graph_relation<false>(4, graph, 1, 0, 1, Coefficient(1),
                                  Coefficient(0), Coefficient(3)) ==
           Poly_Con_Relation::strictly_intersects() &&
         Q::graph_relation<true>(4, graph, 2, 0, 2, Coefficient(1),
                                 Coefficient(0), Coefficient(3)) ==
           Poly_Con_Relation::strictly_intersects();
}

/*! @verifies PPL-SPEC-001068 */
bool
disconnected_coordinate_keeps_exact_endpoint_relation() {
  using N = Cache<mpq_class>::Number;
  Cache<mpq_class> graph(3);
  graph.set(0, 1, mpq_class(1));
  graph.set(1, 0, mpq_class(1));
  // The first coordinate ranges over [-1,1]; the second is unrestricted.
  const bool certified = Q::cached_bounds_attained<false, N>(3, graph, 0, 1);
  const auto expected = Poly_Con_Relation::strictly_intersects();
  if (!certified) {
    return Q::graph_relation<false>(3, graph, 1, 0, 1, Coefficient(1),
                                    Coefficient(0),
                                    Coefficient(3)) == expected;
  }
  // A stronger certificate implementation may accept the disconnected graph.
  return Q::bounded_relation(Coefficient(-1), Coefficient(1), Coefficient(1),
                             Coefficient(1), Coefficient(3)) == expected;
}

/*! @verifies PPL-SPEC-001158 */
bool
finite_octagonal_edges_can_overflow_candidate_arithmetic() {
#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  using N = Cache<double>::Number;
  Cache<double> graph(4);
  const double maximum = std::numeric_limits<double>::max();
  graph.set(0, 1, maximum);
  graph.set(0, 2, -maximum);
  graph.set(3, 1, -maximum);
  // This coherent, strongly closed graph is nonempty: x=M/2,y=-M/2
  // satisfies every finite edge. Its reverse objective endpoint is unbounded.
  const mpq_class half = mpq_class(maximum) / 2;
  const std::vector<mpq_class> witness{half, -half, -half, half};
  for (dimension_type i = 0; i != 4; ++i) {
    for (dimension_type j = 0; j != 4; ++j) {
      if (i != j && std::isfinite(graph(i, j).raw_value()) &&
          witness[j] - witness[i] > mpq_class(graph(i, j).raw_value())) {
        return false;
      }
    }
  }
  // M-(-M) overflows the native upward candidate; exact fallback remains
  // sound.
  return !Q::cached_bounds_attained<true, N>(4, graph, 0, 2) &&
         Q::graph_relation<true>(4, graph, 2, 0, 2, Coefficient(1),
                                 Coefficient(0), Coefficient(3)) ==
           Poly_Con_Relation::strictly_intersects();
#else
  return true;
#endif
}
/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
*/
mpz_class
integer_value(const Coefficient& value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

// Enumerate a finite superset of the possible lattice levels. The fixtures'
// finite affine images lie strictly between -32*m and 32*m.
/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001650
*/
Poly_Con_Relation
interval_oracle(bool empty, bool unbounded, const mpq_class& lower,
                const mpq_class& upper, const mpz_class& modulus) {
  if (empty) {
    return Poly_Con_Relation::is_disjoint() &&
           Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  }
  if (unbounded) {
    return Poly_Con_Relation::strictly_intersects();
  }
  for (int i = -32; i <= 32; ++i) {
    const mpq_class level = i * modulus;
    if (lower <= level && level <= upper) {
      return lower == upper
        ? Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates()
        : Poly_Con_Relation::strictly_intersects();
    }
  }
  return Poly_Con_Relation::is_disjoint();
}

/*!
  @verifies PPL-SPEC-001650
*/
template <bool Halve>
bool
native_interval_oracles() {
  using N = Cache<mpq_class>::Number;
  for (int constant : {-2, 0, 2}) {
    const Linear_Expression expression(constant);
    for (int magnitude : {1, 2, 3}) {
      for (int lower : {-2, -1, 0, 1}) {
        for (int upper : {lower, lower + 1, lower + 2}) {
          N neg_lower, upper_bound;
          assign_r(neg_lower, -lower, ROUND_NOT_NEEDED);
          assign_r(upper_bound, upper, ROUND_NOT_NEEDED);
          const mpq_class scale = mpq_class(magnitude) / (Halve ? 2 : 1);
          const mpq_class low = constant + scale * lower;
          const mpq_class high = constant + scale * upper;
          for (int modulus : {1, 3, 7}) {
            if (Q::native_interval_relation<Halve>(expression,
                  Coefficient(magnitude), neg_lower, upper_bound,
                  Coefficient(modulus)) !=
                interval_oracle(false, false, low, high, mpz_class(modulus))) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001650 Checks signed and fractional endpoints,
    nonzero affine offsets, strict intersection and congruent singletons.
*/
bool
native_interval_classification_matches_lattice_levels() {
  return native_interval_oracles<false>() && native_interval_oracles<true>();
}

/*!
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
*/
template <typename Shape>
bool
public_congruence_oracles() {
  for (unsigned dimension : {0U, 1U, 2U, 4U}) {
    for (unsigned model = 0; model != 4; ++model) {
      Shape input(dimension, model == 3 ? EMPTY : UNIVERSE);
      if (dimension != 0 && model == 0) {
        for (unsigned i = 0; i != dimension; ++i) {
          input.add_constraint(Variable(i) >= -1);
          input.add_constraint(Variable(i) <= 2);
        }
      }
      if (dimension != 0 && model == 1) {
        input.add_constraint(Variable(0) >= -1);
        input.add_constraint(Variable(0) <= 2);
        for (unsigned i = 1; i != dimension; ++i) {
          input.add_constraint(Variable(i) - Variable(0) == int(i % 2));
        }
      }
      for (unsigned objective = 0; objective != 7; ++objective) {
        Linear_Expression expression;
        expression.set_space_dimension(dimension);
        // Retain a common factor in the expression but not in its modulus.
        expression.set_inhomogeneous_term(
          Coefficient(objective == 6 ? 2 : objective % 3));
        if (dimension != 0 && objective != 0) {
          expression.set_coefficient(Variable(0), Coefficient(1));
          if (dimension > 1 && objective >= 2) {
            expression.set_coefficient(Variable(dimension - 1),
              Coefficient(objective == 2 ? -1 : objective == 3 ? 1 : 2));
          }
          if (objective >= 5) {
            for (unsigned i = 1; i + 1 < dimension; ++i) {
              expression.set_coefficient(Variable(i), Coefficient(i % 2 ? 1 : -1));
            }
          }
          if (objective == 6) {
            expression.set_coefficient(Variable(0), Coefficient(-2));
          }
        }
        for (int modulus : {1, 3, 7}) {
          const Congruence cg = (expression %= 0) / Coefficient(modulus);
          const Linear_Expression normalized(cg.expression());
          mpq_class lower = integer_value(normalized.inhomogeneous_term());
          mpq_class upper = lower;
          mpq_class root_coefficient = 0;
          bool nonconstant = false;
          for (unsigned i = 0; i != dimension; ++i) {
            const mpq_class a = i < normalized.space_dimension()
              ? mpq_class(integer_value(normalized.coefficient(Variable(i))))
              : mpq_class(0);
            nonconstant = nonconstant || a != 0;
            if (model == 1) {
              root_coefficient += a;
              lower += a * int(i % 2);
              upper = lower;
            } else if (model == 0) {
              lower += a * (a < 0 ? 2 : -1);
              upper += a * (a < 0 ? -1 : 2);
            }
          }
          if (model == 1) {
            lower += root_coefficient * (root_coefficient < 0 ? 2 : -1);
            upper += root_coefficient * (root_coefficient < 0 ? -1 : 2);
          }
          const auto expected = interval_oracle(model == 3,
            model == 2 && nonconstant, lower, upper, integer_value(cg.modulus()));
          for (bool warm : {false, true}) {
            Shape shape(input);
            if (warm) {
              shape.constraints();
            }
            if (shape.relation_with(cg) != expected || !shape.OK() ||
                shape.space_dimension() != dimension) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001158 Checks direct and general affine images,
    singleton residues, constants, unbounded, empty and zero-dimensional sets,
    including cold and warm caches and integer-bound real semantics.
*/
bool
congruence_queries_match_analytic_images() {
  return public_congruence_oracles<BD_Shape<mpq_class>>() &&
         public_congruence_oracles<BD_Shape<mpz_class>>() &&
         public_congruence_oracles<Octagonal_Shape<mpq_class>>() &&
         public_congruence_oracles<Octagonal_Shape<mpz_class>>();
}

} // namespace

BEGIN_MAIN
DO_TEST(native_interval_classification_matches_lattice_levels);
DO_TEST(congruence_queries_match_analytic_images);
DO_TEST(unbounded_endpoints_have_no_attained_finite_certificate);
DO_TEST(disconnected_coordinate_keeps_exact_endpoint_relation);
DO_TEST(finite_octagonal_edges_can_overflow_candidate_arithmetic);
END_MAIN
