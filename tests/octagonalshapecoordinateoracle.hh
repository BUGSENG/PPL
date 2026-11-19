/* Independent rational models for octagonal coordinate operations.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_COORDINATE_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_COORDINATE_ORACLE_HH 1

#include "octagonalshapeoperationoracle.hh"

namespace Octagonal_Shape_Coordinate_Oracle {

namespace O = Octagonal_Shape_Operation_Oracle;
namespace V = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
using O::Hull;
using C::Halfspace;
using C::Halfspaces;
using C::Linear;

/*!
  @verifies PPL-SPEC-001202
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001204
  @verifies PPL-SPEC-001205
*/
struct Set {
  unsigned dimension;
  Halfspaces rows;
};

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
*/
inline Set
lift(Set x, unsigned count, bool zeros) {
  const unsigned old = x.dimension;
  x.dimension += count;
  for (auto& row : x.rows) {
    row.a.resize(x.dimension);
  }
  if (zeros) {
    for (unsigned j = old; j != x.dimension; ++j) {
      for (int sign : {-1, 1}) {
        Halfspace row{std::vector<mpq_class>(x.dimension), 0, false};
        row.a[j] = sign;
        x.rows.push_back(std::move(row));
      }
    }
  }
  return x;
}

// Eliminate absent coordinates by rational Fourier--Motzkin elimination,
// then relabel the remaining columns. No bound-matrix closure is reproduced.
/*!
  @verifies PPL-SPEC-001200
  @verifies PPL-SPEC-001201
  @verifies PPL-SPEC-001202
*/
inline Set
project(const Set& x, const std::vector<unsigned>& order) {
  Halfspaces rows = x.rows;
  for (unsigned i = 0; i != x.dimension; ++i) {
    if (std::find(order.begin(), order.end(), i) == order.end()) {
      rows = C::parallel_tighten(Box_Refinement_Oracle::eliminate(rows, i));
    }
  }
  Set result{static_cast<unsigned>(order.size()), {}};
  for (const auto& row : rows) {
    Halfspace relabeled{std::vector<mpq_class>(order.size()), row.b,
                        row.strict};
    for (unsigned i = 0; i != order.size(); ++i) {
      relabeled.a[i] = row.a[order[i]];
    }
    result.rows.push_back(std::move(relabeled));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001205
*/
inline Set
forget(const Set& x, const std::vector<unsigned>& retained) {
  const auto projection = project(x, retained);
  Set result{x.dimension, {}};
  for (const auto& row : projection.rows) {
    Halfspace restored{std::vector<mpq_class>(x.dimension), row.b,
                       row.strict};
    for (unsigned i = 0; i != retained.size(); ++i) {
      restored.a[retained[i]] = row.a[i];
    }
    result.rows.push_back(std::move(restored));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001203
*/
inline Set
expanded(const Set& x, unsigned variable, unsigned count) {
  Set result = lift(x, count, false);
  for (unsigned j = x.dimension; j != result.dimension; ++j) {
    for (const auto& old : x.rows) {
      Halfspace row = old;
      row.a.resize(result.dimension);
      row.a[j] = row.a[variable];
      row.a[variable] = 0;
      result.rows.push_back(std::move(row));
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001204
*/
inline Hull
union_hull(unsigned n, const std::vector<Set>& alternatives) {
  Hull result{n, true, {}};
  for (const auto& set : alternatives) {
    if (!V::empty(n, set.rows)) {
      result.empty = false;
      break;
    }
  }
  if (result.empty) {
    return result;
  }
  for (const auto& normal : V::normals(n)) {
    const std::vector<mpq_class> objective(normal.begin(), normal.end());
    bool seen = false, unbounded = false;
    mpq_class maximum;
    for (const auto& set : alternatives) {
      const auto range = C::project(n, set.rows, objective);
      if (range.empty) {
        continue;
      }
      if (range.axis.upper_infinite) {
        unbounded = true;
        break;
      }
      if (!seen || range.axis.upper > maximum) {
        maximum = range.axis.upper;
      }
      seen = true;
    }
    if (seen && !unbounded) {
      result.bounds.push_back({objective, maximum, false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001204
*/
inline Hull
folded(const Set& x, const std::vector<unsigned>& removed,
       unsigned destination) {
  std::vector<unsigned> order;
  for (unsigned i = 0; i != x.dimension; ++i) {
    if (std::find(removed.begin(), removed.end(), i) == removed.end()) {
      order.push_back(i);
    }
  }
  std::vector<Set> alternatives{project(x, order)};
  for (unsigned source : removed) {
    auto replacement = order;
    *std::find(replacement.begin(), replacement.end(), destination) = source;
    alternatives.push_back(project(x, replacement));
  }
  return union_hull(static_cast<unsigned>(order.size()), alternatives);
}

/*!
  @verifies PPL-SPEC-001202
*/
template <typename T>
Set
model(unsigned n, const std::vector<Linear>& rows) {
  const auto value = O::conjunction<T>(n, rows);
  return {n, O::denotation(value)};
}

/*!
  @verifies PPL-SPEC-001202
*/
template <typename T>
bool
matches(const Octagonal_Shape<T>& value, const Set& expected,
        bool exact = true) {
  if (!value.OK() || value.space_dimension() != expected.dimension) {
    return false;
  }
  const auto observed = V::observe(value);
  return C::subset(expected.dimension, expected.rows, observed.rows) &&
         (!exact ||
          C::subset(expected.dimension, observed.rows, expected.rows));
}

/* @verifies PPL-SPEC-001198
   @verifies PPL-SPEC-001199
   @verifies PPL-SPEC-001200
   @verifies PPL-SPEC-001201
   @verifies PPL-SPEC-001202
   @verifies PPL-SPEC-001203
   @verifies PPL-SPEC-001204
   @verifies PPL-SPEC-001205 */
template <typename T>
bool
matches(const Octagonal_Shape<T>& value, const Hull& expected,
        bool exact = true) {
  return matches(value, Set{expected.dimension, O::denotation(expected)},
                 exact);
}
} // namespace Octagonal_Shape_Coordinate_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_COORDINATE_ORACLE_HH)
