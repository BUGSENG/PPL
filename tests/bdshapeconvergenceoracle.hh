/* Independent transition models for bounded-difference convergence.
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

#ifndef PPL_TEST_BD_SHAPE_CONVERGENCE_ORACLE_HH
#define PPL_TEST_BD_SHAPE_CONVERGENCE_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "bdshapeoperationoracle.hh"
#include <optional>

namespace BD_Shape_Convergence_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace O = BD_Shape_Operation_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;
using C::Linear;

/*!
  @verifies PPL-SPEC-001124
*/
inline bool
included(const Hull& a, const Hull& b) {
  return C::subset(a.dimension, C::denotation(a), C::denotation(b));
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
  @verifies PPL-SPEC-001128
*/
inline std::optional<mpq_class>
support(const Hull& value, const std::vector<int>& normal) {
  if (value.empty) {
    throw std::invalid_argument("Empty support oracle input.");
  }
  const auto bound =
    C::project(value.dimension, C::denotation(value),
               std::vector<mpq_class>(normal.begin(), normal.end()));
  if (bound.axis.upper_infinite) {
    return std::nullopt;
  }
  return bound.axis.upper;
}

// Every implication is checked by exact rational elimination, independently
// of the library's shortest-path closure and reduction algorithms.
/* @verifies PPL-SPEC-001120
   @verifies PPL-SPEC-001122
   @verifies PPL-SPEC-001124
   @verifies PPL-SPEC-001126
   @verifies PPL-SPEC-001127 */
inline Halfspaces
irredundant(const Hull& value) {
  Halfspaces result = C::denotation(value);
  for (std::size_t i = 0; i < result.size();) {
    Halfspaces without = result;
    const Halfspace row = without[i];
    without.erase(without.begin() + i);
    if (C::subset(value.dimension, without, {row})) {
      result.swap(without);
    } else {
      ++i;
    }
  }
  return result;
}

/* @verifies PPL-SPEC-001120
   @verifies PPL-SPEC-001122
   @verifies PPL-SPEC-001124
   @verifies PPL-SPEC-001126
   @verifies PPL-SPEC-001127 */
inline Hull
standard_equal_dimension(const Hull& current, const Hull& previous) {
  if (current.dimension != previous.dimension ||
      !included(previous, current)) {
    throw std::invalid_argument("Unordered widening oracle inputs.");
  }
  if (previous.empty) {
    return current;
  }
  if (C::affine_dimension(previous) != C::affine_dimension(current)) {
    throw std::invalid_argument("Unequal affine dimensions in basis oracle.");
  }
  Halfspaces kept;
  for (const auto& row : irredundant(previous)) {
    if (C::subset(current.dimension, C::denotation(current), {row})) {
      kept.push_back(row);
    }
  }
  return C::projected_hull(current.dimension, kept);
}

// Independent H79 selection for affine-dimension changes. A current supporting
// hyperplane has the saturation pattern of a previous equality or facet iff
// its nonempty face has codimension zero or one. Exact elimination and rank
// are independent of the implementation's graph reduction and leader map.
/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline Hull
standard(const Hull& current, const Hull& previous) {
  if (current.dimension != previous.dimension || !included(previous, current)) {
    throw std::invalid_argument("Unordered standard widening inputs.");
  }
  if (previous.empty || current.empty || current.dimension == 0) {
    return current;
  }
  const unsigned dimension = C::affine_dimension(previous);
  if (dimension == C::affine_dimension(current)) {
    return standard_equal_dimension(current, previous);
  }
  Halfspaces kept;
  for (const auto& bound : C::denotation(current)) {
    Halfspaces face = C::denotation(previous);
    Halfspace opposite = bound;
    for (auto& a : opposite.a) {
      a = -a;
    }
    opposite.b = -opposite.b;
    face.push_back(opposite);
    if (!C::project(current.dimension, face,
                     std::vector<mpq_class>(current.dimension)).empty
        && C::affine_dimension(Hull{current.dimension, false, face}) + 1
             >= dimension) {
      kept.push_back(bound);
    }
  }
  return C::projected_hull(current.dimension, kept);
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline Hull
bhmz(const Hull& current, const Hull& previous) {
  if (current.dimension != previous.dimension ||
      !included(previous, current)) {
    throw std::invalid_argument("Unordered semantic widening inputs.");
  }
  if (previous.empty || C::affine_dimension(previous) == 0 ||
      C::affine_dimension(previous) != C::affine_dimension(current)) {
    return current;
  }
  return standard_equal_dimension(current, previous);
}

/*!
  @verifies PPL-SPEC-001120
*/
template <typename T>
Hull
cc76(const Hull& current, const Hull& previous,
     const std::vector<mpq_class>& thresholds) {
  if (current.dimension != previous.dimension ||
      !included(previous, current) ||
      !std::is_sorted(thresholds.begin(), thresholds.end())) {
    throw std::invalid_argument("Invalid threshold oracle inputs.");
  }
  if (previous.empty || current.empty || current.dimension == 0) {
    return current;
  }
  Halfspaces result;
  for (const auto& normal : C::normals(current.dimension)) {
    const auto x = support(current, normal), y = support(previous, normal);
    if (!x) {
      continue;
    }
    mpq_class bound = *x;
    if (y && *x > *y) {
      const auto threshold = std::find_if(
        thresholds.begin(), thresholds.end(), [&](const mpq_class& stop) {
          return stop >= *x;
        });
      if (threshold == thresholds.end()) {
        continue;
      }
      bound = C::upper_bound<T>(*threshold);
    }
    result.push_back(
      {std::vector<mpq_class>(normal.begin(), normal.end()), bound, false});
  }
  return C::projected_hull(current.dimension, result);
}

/*!
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline const std::vector<mpq_class>&
default_stops() {
  static const std::vector<mpq_class> values{-2, -1, 0, 1, 2};
  return values;
}

/*!
  @verifies PPL-SPEC-001124
*/
inline Hull
narrowing(const Hull& current, const Hull& previous) {
  if (current.dimension != previous.dimension ||
      !included(current, previous)) {
    throw std::invalid_argument("Unordered narrowing oracle inputs.");
  }
  if (current.empty || current.dimension == 0) {
    return current;
  }
  Halfspaces result;
  for (const auto& normal : C::normals(current.dimension)) {
    auto bound = support(previous, normal);
    if (!bound) {
      bound = support(current, normal);
    }
    if (bound) {
      result.push_back({std::vector<mpq_class>(normal.begin(), normal.end()),
                        *bound, false});
    }
  }
  return C::projected_hull(current.dimension, result);
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
template <typename T>
Hull
limiting_shape(const Hull& current, const std::vector<Linear>& limits) {
  Halfspaces result;
  for (const auto& raw : limits) {
    if (raw.a.size() > current.dimension || raw.relation == 2) {
      throw std::invalid_argument("Invalid limiting oracle descriptor.");
    }
    if (std::all_of(raw.a.begin(), raw.a.end(), [](int a) {
          return a == 0;
        })) {
      continue;
    }
    auto normalized = O::normalized<T>(raw, true, false);
    for (auto& row : normalized) {
      row.a.resize(current.dimension);
    }
    if (C::subset(current.dimension, C::denotation(current), normalized)) {
      result.insert(result.end(), normalized.begin(), normalized.end());
    }
  }
  return C::projected_hull(current.dimension, result);
}

/* @verifies PPL-SPEC-001120
   @verifies PPL-SPEC-001122
   @verifies PPL-SPEC-001124
   @verifies PPL-SPEC-001126
   @verifies PPL-SPEC-001127 */
inline Halfspaces
polyhedral_limits(const Hull& current, const std::vector<Linear>& limits) {
  Halfspaces result;
  for (const auto& raw : limits) {
    if (raw.a.size() > current.dimension || raw.relation == 2) {
      throw std::invalid_argument(
        "Invalid polyhedral limit oracle descriptor.");
    }
    auto rows = BD_Shape_Value_Oracle::halfspaces(PPL_Test::checked_integer_cast<unsigned>(raw.a.size()), {raw});
    for (auto& row : rows) {
      row.a.resize(current.dimension);
    }
    if (C::subset(current.dimension, C::denotation(current), rows)) {
      result.insert(result.end(), rows.begin(), rows.end());
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline Hull
polyhedral_limit(const Hull& current, const Hull& widened,
                 const std::vector<Linear>& limits) {
  auto rows = C::denotation(widened);
  const auto selected = polyhedral_limits(current, limits);
  rows.insert(rows.end(), selected.begin(), selected.end());
  return C::projected_hull(current.dimension, rows);
}

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
struct Delayed {
  Hull value;
  unsigned tokens;
};

/*!
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline Delayed
delay(const Hull& current, const Hull& undelayed, unsigned tokens) {
  if (!included(current, undelayed)) {
    throw std::invalid_argument("Non-enclosing widening oracle result.");
  }
  if (tokens == 0) {
    return {undelayed, 0};
  }
  return {current, tokens - unsigned(!O::equivalent(current, undelayed))};
}
} // namespace BD_Shape_Convergence_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_CONVERGENCE_ORACLE_HH)
