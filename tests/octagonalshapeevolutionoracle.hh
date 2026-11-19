/* Independent signed-support, integer-fiber and wrapping evolution models.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_EVOLUTION_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_EVOLUTION_ORACLE_HH 1

#include "bdshapeevolutionoracle.hh"
#include "octagonalshapevalueoracle.hh"

namespace Octagonal_Shape_Evolution_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace O = Octagonal_Shape_Value_Oracle;
namespace E = BD_Shape_Evolution_Oracle;
namespace V = BD_Shape_Value_Oracle;
namespace M = Wrapping_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;
using E::ceil;
using E::floor;
using E::integer_slices;
using E::integer_restriction;
using E::wrapped_slices;
using E::wrapping;

// These models keep all signed-sum rows; they never take a BD projection.
/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <typename T>
Hull
conjunction(unsigned n, const std::vector<C::Linear>& rows) {
  Halfspaces primitive = O::primitive_normalization<T>(n, rows);
  return {n, O::empty(n, primitive), std::move(primitive)};
}

/* @verifies PPL-SPEC-001222
   @verifies PPL-SPEC-001223
   @verifies PPL-SPEC-001224
   @verifies PPL-SPEC-001225 */
template <typename T>
Hull
observed(const Octagonal_Shape<T>& value) {
  auto r = O::observe(value);
  const bool empty = O::empty(r.dimension, r.rows);
  return {r.dimension, empty, std::move(r.rows)};
}

/*!
  @verifies PPL-SPEC-001222
*/
inline bool
equivalent(const Hull& x, const Hull& y) {
  return x.dimension == y.dimension &&
         O::same(x.dimension, C::denotation(x), C::denotation(y));
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
matches(const Octagonal_Shape<T>& value, const Hull& expected) {
  return O::matches(value, expected.dimension, C::denotation(expected));
}

/*!
  @verifies PPL-SPEC-001225
*/
template <typename T>
bool
encloses(const Octagonal_Shape<T>& value, const Hull& required) {
  return value.space_dimension() == required.dimension && value.OK() &&
         C::subset(required.dimension, C::denotation(required),
                   O::observe(value).rows);
}

/*!
  @verifies PPL-SPEC-001222
*/
inline std::optional<mpq_class>
support(const Hull& value, const std::vector<int>& normal) {
  if (value.empty) {
    throw std::invalid_argument("Empty signed-support input.");
  }
  const auto r =
    C::project(value.dimension, C::denotation(value),
               std::vector<mpq_class>(normal.begin(), normal.end()));
  return r.axis.upper_infinite ? std::nullopt
                               : std::optional<mpq_class>(r.axis.upper);
}

/*!
  @verifies PPL-SPEC-001222
*/
template <typename T>
Hull
converted(const Hull& exact) {
  if (exact.empty) {
    return exact;
  }
  Halfspaces rows;
  for (const auto& normal : O::normals(exact.dimension)) {
    const auto bound = support(exact, normal);
    if (!bound) {
      continue;
    }
    const unsigned nonzero =
      unsigned(std::count_if(normal.begin(), normal.end(), [](int a) {
        return a != 0;
      }));
    const mpq_class scale = nonzero == 1 ? 2 : 1;
    rows.push_back({std::vector<mpq_class>(normal.begin(), normal.end()),
                    C::upper_bound<T>(scale * *bound) / scale, false});
  }
  return {exact.dimension, false, std::move(rows)};
}

/*!
  @verifies PPL-SPEC-001222
*/
inline Hull
time(const Hull& states, const Hull& rates) {
  if (states.dimension != rates.dimension) {
    throw std::invalid_argument("Different time-model dimensions.");
  }
  if (states.empty || rates.empty) {
    return {states.dimension, true, {}};
  }
  Halfspaces rows;
  for (const auto& normal : O::normals(states.dimension)) {
    const auto p = support(states, normal), q = support(rates, normal);
    if (p && q && *q <= 0) {
      rows.push_back(
        {std::vector<mpq_class>(normal.begin(), normal.end()), *p, false});
    }
  }
  return {states.dimension, false, std::move(rows)};
}

// Positive common time is modeled by displacement r=lambda*q. Adding the
// zero-time supports gives the closed octagonal hull, including limiting
// rays.
/*!
  @verifies PPL-SPEC-001222
*/
inline Hull
homogenized_time(const Hull& states, const Hull& rates) {
  if (states.dimension != rates.dimension) {
    throw std::invalid_argument("Different homogeneous-model dimensions.");
  }
  const unsigned n = states.dimension, dimension = 3 * n + 1, t = 2 * n;
  if (states.empty || rates.empty) {
    return {n, true, {}};
  }
  Halfspaces rows;
  for (const Halfspace& old : C::denotation(states)) {
    Halfspace h{std::vector<mpq_class>(dimension), old.b, old.strict};
    for (unsigned i = 0; i != n; ++i) {
      h.a[i] = old.a[i];
    }
    rows.push_back(h);
  }
  for (const Halfspace& old : C::denotation(rates)) {
    Halfspace h{std::vector<mpq_class>(dimension), 0, old.strict};
    for (unsigned i = 0; i != n; ++i) {
      h.a[n + i] = old.a[i];
    }
    h.a[t] = -old.b;
    rows.push_back(h);
  }
  Halfspace positive{std::vector<mpq_class>(dimension), 0, true};
  positive.a[t] = -1;
  rows.push_back(positive);
  for (unsigned i = 0; i != n; ++i) {
    Halfspace graph{std::vector<mpq_class>(dimension), 0, false};
    graph.a[i] = graph.a[n + i] = -1;
    graph.a[t + 1 + i] = 1;
    rows.push_back(graph);
    for (auto& a : graph.a) {
      a = -a;
    }
    rows.push_back(graph);
  }
  Halfspaces result;
  for (const auto& normal : O::normals(n)) {
    std::vector<mpq_class> objective(dimension);
    for (unsigned i = 0; i != n; ++i) {
      objective[t + 1 + i] = normal[i];
    }
    const auto r = C::project(dimension, rows, objective);
    const auto zero = support(states, normal);
    if (!r.axis.upper_infinite && zero) {
      result.push_back({std::vector<mpq_class>(normal.begin(), normal.end()),
                        std::max(r.axis.upper, *zero), false});
    }
  }
  return {n, false, std::move(result)};
}
} // namespace Octagonal_Shape_Evolution_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_EVOLUTION_ORACLE_HH)
