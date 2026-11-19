/* Independent rational models for bounded-difference coordinate operations.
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

#ifndef PPL_TEST_BD_SHAPE_COORDINATE_ORACLE_HH
#define PPL_TEST_BD_SHAPE_COORDINATE_ORACLE_HH 1

#include "bdshapeconversionoracle.hh"

namespace BD_Shape_Coordinate_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;
using V::Linear;

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001107
*/
struct Set {
  unsigned dimension;
  Halfspaces rows;
};

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
inline Set
model(unsigned n, const std::vector<Linear>& rows) {
  return {n, V::halfspaces(n, rows)};
}

/* @verifies PPL-SPEC-001102
   @verifies PPL-SPEC-001103
   @verifies PPL-SPEC-001104
   @verifies PPL-SPEC-001105
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001107
   @verifies PPL-SPEC-001108 */
inline Hull
hull(const Set& x) {
  return C::projected_hull(x.dimension, x.rows);
}

/*!
  @verifies PPL-SPEC-001108
*/
inline bool
empty(const Set& x) {
  return C::project(x.dimension, x.rows, std::vector<mpq_class>(x.dimension))
    .empty;
}

/* @verifies PPL-SPEC-001102
   @verifies PPL-SPEC-001103
   @verifies PPL-SPEC-001104
   @verifies PPL-SPEC-001105
   @verifies PPL-SPEC-001106
   @verifies PPL-SPEC-001107
   @verifies PPL-SPEC-001108 */
inline bool
same(const Set& a, const Set& b) {
  return a.dimension == b.dimension &&
         C::subset(a.dimension, a.rows, b.rows) &&
         C::subset(a.dimension, b.rows, a.rows);
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
*/
inline Set
lift(Set x, unsigned count, bool zeros) {
  const unsigned old = x.dimension;
  x.dimension += count;
  for (auto& h : x.rows) {
    h.a.resize(x.dimension);
  }
  if (zeros) {
    for (unsigned j = old; j < x.dimension; ++j) {
      for (int sign : {-1, 1}) {
        Halfspace h{std::vector<mpq_class>(x.dimension), 0, false};
        h.a[j] = sign;
        x.rows.push_back(h);
      }
    }
  }
  return x;
}

/*!
  @verifies PPL-SPEC-001104
*/
inline Set
product(const Set& a, const Set& b) {
  Set result = lift(a, b.dimension, false);
  for (const auto& h : b.rows) {
    Halfspace row{std::vector<mpq_class>(result.dimension), h.b, h.strict};
    for (unsigned i = 0; i < b.dimension; ++i) {
      row.a[a.dimension + i] = h.a[i];
    }
    result.rows.push_back(row);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
*/
inline Set
project(const Set& x, const std::vector<unsigned>& order) {
  Halfspaces rows = x.rows;
  for (unsigned i = 0; i < x.dimension; ++i) {
    if (std::find(order.begin(), order.end(), i) == order.end()) {
      rows = C::parallel_tighten(Box_Refinement_Oracle::eliminate(rows, i));
    }
  }
  Set result{static_cast<unsigned>(order.size()), {}};
  for (const auto& h : rows) {
    Halfspace row{std::vector<mpq_class>(order.size()), h.b, h.strict};
    for (unsigned i = 0; i < order.size(); ++i) {
      row.a[i] = h.a[order[i]];
    }
    result.rows.push_back(row);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001107
*/
inline Set
expanded(const Set& x, unsigned variable, unsigned replicas,
         bool common = false) {
  Set result = lift(x, replicas, false);
  for (unsigned j = x.dimension; j < result.dimension; ++j) {
    for (const auto& h : x.rows) {
      Halfspace row = h;
      row.a.resize(result.dimension);
      row.a[j] = row.a[variable];
      row.a[variable] = 0;
      result.rows.push_back(row);
    }
  }
  if (common) {
    for (unsigned j = x.dimension + 1; j < result.dimension; ++j) {
      for (int sign : {-1, 1}) {
        Halfspace row{std::vector<mpq_class>(result.dimension), 0, false};
        row.a[x.dimension] = sign;
        row.a[j] = -sign;
        result.rows.push_back(row);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001108
*/
inline Hull
union_hull(unsigned n, const std::vector<Set>& alternatives) {
  Hull result{n, true, {}};
  for (const auto& x : alternatives) {
    if (!empty(x)) {
      result.empty = false;
      break;
    }
  }
  if (result.empty) {
    return result;
  }
  for (const auto& normal : C::normals(n)) {
    const std::vector<mpq_class> objective(normal.begin(), normal.end());
    bool unbounded = false, seen = false;
    mpq_class upper;
    for (const auto& x : alternatives) {
      const auto range = C::project(n, x.rows, objective);
      if (range.empty) {
        continue;
      }
      if (range.axis.upper_infinite) {
        unbounded = true;
        break;
      }
      if (!seen || range.axis.upper > upper) {
        upper = range.axis.upper;
      }
      seen = true;
    }
    if (!unbounded && seen) {
      result.bounds.push_back({objective, upper, false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001108
*/
inline Hull
folded(const Set& x, const std::vector<unsigned>& removed,
       unsigned destination) {
  std::vector<unsigned> order;
  for (unsigned i = 0; i < x.dimension; ++i) {
    if (std::find(removed.begin(), removed.end(), i) == removed.end()) {
      order.push_back(i);
    }
  }
  std::vector<Set> alternatives{project(x, order)};
  for (unsigned source : removed) {
    auto substitution = order;
    *std::find(substitution.begin(), substitution.end(), destination) =
      source;
    alternatives.push_back(project(x, substitution));
  }
  return union_hull(static_cast<unsigned>(order.size()), alternatives);
}

/*!
  @verifies PPL-SPEC-001107
*/
inline bool
member(const Set& x, const std::vector<mpq_class>& point) {
  if (point.size() != x.dimension) {
    return false;
  }
  for (const auto& h : x.rows) {
    mpq_class dot = 0;
    for (unsigned i = 0; i < x.dimension; ++i) {
      dot += h.a[i] * point[i];
    }
    if (h.strict ? dot >= h.b : dot > h.b) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001102
  @verifies PPL-SPEC-001103
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001105
  @verifies PPL-SPEC-001106
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
*/
inline std::vector<std::vector<Linear>>
systems(unsigned n) {
  auto result = V::systems(n);
  if (n > 1) {
    std::vector<int> a(n);
    a[0] = 1;
    a[1] = -1;
    result.push_back({{a, -1, 1}});
  }
  if (n > 2) {
    std::vector<int> a(n), b(n), c(n);
    a[0] = 1;
    a[1] = -1;
    b[1] = 1;
    b[2] = -1;
    c[2] = 1;
    result.push_back({{a, -1, 1}, {b, -2, 1}, {c, 0, 1}});
    result.push_back({{a, 0, 0}, {b, -1, 0}, {c, 1, 1}});
    result.push_back(
      {{a, -1, 1}, {b, -2, 1}, {std::vector<int>{-1, 0, 1}, 2, 1}});
  }
  return result;
}
} // namespace BD_Shape_Coordinate_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_COORDINATE_ORACLE_HH)
