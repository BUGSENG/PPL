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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "Shape_Congruence_Queries.hh"
#include <cmath>
#include <limits>
#include <vector>

namespace {

namespace Q = Implementation::Shape_Congruence_Queries;

template <typename T>
struct Cache {
  using Number = Checked_Number<T, WRD_Extended_Number_Policy>;
  dimension_type size;
  std::vector<Number> values;

  explicit Cache(dimension_type n) : size(n), values(n * n) {
    for (auto& x : values) {
      assign_r(x, PLUS_INFINITY, ROUND_IGNORE);
    }
  }

  const Number&
  operator()(dimension_type i, dimension_type j) const {
    return values[i * size + j];
  }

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
} // namespace

BEGIN_MAIN
DO_TEST(unbounded_endpoints_have_no_attained_finite_certificate);
DO_TEST(disconnected_coordinate_keeps_exact_endpoint_relation);
DO_TEST(finite_octagonal_edges_can_overflow_candidate_arithmetic);
END_MAIN
