/* Independent real and integer set models for octagonal operations.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_OPERATION_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_OPERATION_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "octagonalshapevalueoracle.hh"
#include <functional>

namespace Octagonal_Shape_Operation_Oracle {

namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Linear;

/*!
  @verifies PPL-SPEC-001174
*/
struct Hull {
  unsigned dimension;
  bool empty;
  Halfspaces bounds;
};

/*!
  @verifies PPL-SPEC-001174
*/
inline Halfspaces
denotation(const Hull& h) {
  return h.empty
           ? Halfspaces{{std::vector<mpq_class>(h.dimension), -1, false}}
           : h.bounds;
}

/*!
  @verifies PPL-SPEC-001174
*/
inline Hull
from_rows(unsigned n, Halfspaces rows) {
  return {n, O::empty(n, rows), std::move(rows)};
}

/*!
  @verifies PPL-SPEC-001174
*/
inline bool
same(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    return false;
  }
  return O::same(a.dimension, denotation(a), denotation(b));
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
inline bool
subset(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  return C::subset(a.dimension, denotation(a), denotation(b));
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
Hull
observe(const Octagonal_Shape<T>& value) {
  auto observed = O::observe(value);
  return from_rows(observed.dimension, std::move(observed.rows));
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
bool
matches(const Octagonal_Shape<T>& value, const Hull& expected) {
  return value.OK() && value.space_dimension() == expected.dimension &&
         same(observe(value), expected);
}

/* @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
inline Halfspaces
together(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  auto rows = denotation(a);
  const auto other = denotation(b);
  rows.insert(rows.end(), other.begin(), other.end());
  return rows;
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
inline Hull
intersection(const Hull& a, const Hull& b) {
  return from_rows(a.dimension, together(a, b));
}

/* @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
inline Halfspace
complement(Halfspace row) {
  for (auto& a : row.a) {
    a = -a;
  }
  row.b = -row.b;
  row.strict = !row.strict;
  return row;
}

/*!
  @verifies PPL-SPEC-001174
*/
inline bool
supported(const Linear& raw) {
  unsigned count = 0;
  mpz_class magnitude = 0;
  for (int coefficient : raw.a) {
    if (!coefficient) {
      continue;
    }
    mpz_class current = coefficient;
    if (current < 0) {
      current = -current;
    }
    if (++count > 2 || (count == 2 && current != magnitude)) {
      return false;
    }
    magnitude = current;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
Halfspaces
normalized(const Linear& raw, bool ignore_unsupported = false,
           bool relax_strict = false) {
  if (!supported(raw)) {
    if (ignore_unsupported) {
      return {};
    }
    throw std::invalid_argument("Unsupported model descriptor.");
  }
  const unsigned count = PPL_Test::checked_integer_cast<unsigned>(std::count_if(raw.a.begin(), raw.a.end(), [](int a) {
    return a != 0;
  }));
  if (count && raw.relation == 2 && !relax_strict) {
    throw std::invalid_argument("A strict nonconstant model addition.");
  }
  auto rows = V::halfspaces(PPL_Test::checked_integer_cast<unsigned>(raw.a.size()), {raw});
  if (!count) {
    return rows;
  }
  for (auto& row : rows) {
    const auto first =
      std::find_if(row.a.begin(), row.a.end(), [](const mpq_class& a) {
        return a != 0;
      });
    const mpq_class magnitude = *first < 0 ? -*first : *first;
    for (auto& a : row.a) {
      a /= magnitude;
    }
    const mpq_class encoding = count == 1 ? 2 : 1;
    row.b = C::upper_bound<T>(encoding * row.b / magnitude) / encoding;
    row.strict = false;
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
Hull
conjoin(const Hull& entry, const Linear& raw, bool ignore_unsupported = false,
        bool relax_strict = false) {
  if (raw.a.size() > entry.dimension) {
    throw std::invalid_argument("Large model descriptor.");
  }
  auto rows = denotation(entry);
  auto extra = normalized<T>(raw, ignore_unsupported, relax_strict);
  for (auto& row : extra) {
    row.a.resize(entry.dimension);
  }
  rows.insert(rows.end(), extra.begin(), extra.end());
  return from_rows(entry.dimension, std::move(rows));
}

/*!
  @verifies PPL-SPEC-001174
*/
template <class T>
Hull
conjunction(unsigned n, const std::vector<Linear>& raw) {
  Hull result{n, false, {}};
  for (const auto& row : raw) {
    result = conjoin<T>(result, row);
  }
  return result;
}

// Derive each support from the complete source real conjunction. Unary
// doubling precedes rounding; no graph closure recurrence is reproduced.
/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
Hull
hull(unsigned n, const Halfspaces& source) {
  Hull result{n, O::empty(n, source), {}};
  if (result.empty) {
    return result;
  }
  for (const auto& a : O::normals(n)) {
    const std::vector<mpq_class> normal(a.begin(), a.end());
    const auto range = C::project(n, source, normal);
    if (range.axis.upper_infinite) {
      continue;
    }
    const mpq_class encoding = std::count_if(a.begin(), a.end(),
                                             [](int v) {
                                               return v != 0;
                                             }) == 1
                                 ? 2
                                 : 1;
    result.bounds.push_back(
      {normal, C::upper_bound<T>(encoding * range.axis.upper) / encoding,
       false});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T = mpq_class>
Hull
upper_bound(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  if (a.empty) {
    return hull<T>(b.dimension, denotation(b));
  }
  if (b.empty) {
    return hull<T>(a.dimension, denotation(a));
  }
  Hull result{a.dimension, false, {}};
  for (const auto& normal : O::normals(a.dimension)) {
    const std::vector<mpq_class> objective(normal.begin(), normal.end());
    const auto left = C::project(a.dimension, a.bounds, objective);
    const auto right = C::project(b.dimension, b.bounds, objective);
    if (left.axis.upper_infinite || right.axis.upper_infinite) {
      continue;
    }
    const mpq_class encoding = std::count_if(normal.begin(), normal.end(),
                                             [](int v) {
                                               return v;
                                             }) == 1
                                 ? 2
                                 : 1;
    result.bounds.push_back(
      {objective,
       C::upper_bound<T>(encoding *
                         std::max(left.axis.upper, right.axis.upper)) /
         encoding,
       false});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
inline bool
union_exact(const Hull& a, const Hull& b) {
  const Hull candidate = upper_bound(a, b);
  if (a.empty || b.empty) {
    return true;
  }
  for (const auto& left : a.bounds) {
    for (const auto& right : b.bounds) {
      auto gap = denotation(candidate);
      gap.push_back(complement(left));
      gap.push_back(complement(right));
      if (!O::empty(a.dimension, gap)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
template <class T>
Hull
difference(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  if (a.empty || b.empty) {
    return hull<T>(a.dimension, denotation(a));
  }
  std::vector<Halfspaces> pieces;
  for (const auto& row : b.bounds) {
    auto piece = denotation(a);
    piece.push_back(complement(row));
    if (!O::empty(a.dimension, piece)) {
      pieces.push_back(std::move(piece));
    }
  }
  Hull result{a.dimension, pieces.empty(), {}};
  if (result.empty) {
    return result;
  }
  for (const auto& normal : O::normals(a.dimension)) {
    const std::vector<mpq_class> objective(normal.begin(), normal.end());
    bool first = true, unbounded = false;
    mpq_class maximum = 0;
    for (const auto& piece : pieces) {
      const auto range = C::project(a.dimension, piece, objective);
      if (range.axis.upper_infinite) {
        unbounded = true;
        break;
      }
      if (first || range.axis.upper > maximum) {
        maximum = range.axis.upper;
      }
      first = false;
    }
    if (unbounded) {
      continue;
    }
    const mpq_class encoding = std::count_if(normal.begin(), normal.end(),
                                             [](int v) {
                                               return v;
                                             }) == 1
                                 ? 2
                                 : 1;
    result.bounds.push_back(
      {objective, C::upper_bound<T>(encoding * maximum) / encoding, false});
  }
  return result;
}

// Admission is explicit: enumerate the entire finite box, not a sample.
// Models outside [-16,16]^n are rejected by this bounded test oracle.
/*!
  @verifies PPL-SPEC-001174
*/
inline std::vector<std::vector<mpq_class>>
integer_points(const Hull& h) {
  std::vector<std::vector<mpq_class>> points;
  if (h.empty) {
    return points;
  }
  std::vector<long> lower(h.dimension), upper(h.dimension);
  for (unsigned i = 0; i < h.dimension; ++i) {
    std::vector<mpq_class> axis(h.dimension);
    axis[i] = 1;
    const auto range = C::project(h.dimension, h.bounds, axis);
    if (range.axis.lower_infinite || range.axis.upper_infinite) {
      throw std::range_error("Unbounded integer model box.");
    }
    mpz_class lo, hi;
    mpz_cdiv_q(lo.get_mpz_t(), range.axis.lower.get_num_mpz_t(),
               range.axis.lower.get_den_mpz_t());
    mpz_fdiv_q(hi.get_mpz_t(), range.axis.upper.get_num_mpz_t(),
               range.axis.upper.get_den_mpz_t());
    if (lo < -16 || hi > 16) {
      throw std::range_error("Large integer model box.");
    }
    lower[i] = lo.get_si();
    upper[i] = hi.get_si();
  }
  std::vector<mpq_class> value(h.dimension);
  std::function<void(unsigned)> visit = [&](unsigned i) {
    if (i == h.dimension) {
      if (O::member(h.bounds, value)) {
        points.push_back(value);
      }
      return;
    }
    for (long coordinate = lower[i]; coordinate <= upper[i]; ++coordinate) {
      value[i] = coordinate;
      visit(i + 1);
    }
  };
  visit(0);
  return points;
}

/*!
  @verifies PPL-SPEC-001174
*/
inline Hull
integer_union_hull(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  auto points = integer_points(a);
  auto other = integer_points(b);
  points.insert(points.end(), other.begin(), other.end());
  Hull result{a.dimension, points.empty(), {}};
  if (result.empty) {
    return result;
  }
  for (const auto& normal : O::normals(a.dimension)) {
    mpq_class maximum;
    bool first = true;
    for (const auto& point : points) {
      mpq_class scalar = 0;
      for (unsigned i = 0; i < a.dimension; ++i) {
        scalar += normal[i] * point[i];
      }
      if (first || scalar > maximum) {
        maximum = scalar;
      }
      first = false;
    }
    result.bounds.push_back(
      {std::vector<mpq_class>(normal.begin(), normal.end()), maximum, false});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001174
*/
inline bool
integer_union_exact(const Hull& a, const Hull& b) {
  const auto candidate = integer_union_hull(a, b);
  for (const auto& point : integer_points(candidate)) {
    if (!O::member(denotation(a), point) &&
        !O::member(denotation(b), point)) {
      return false;
    }
  }
  return true;
}

// A closed polyhedron has one independent affine equation per codimension
// and one inequality per distinct relative facet in a minimum description.
/*!
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
inline unsigned
minimum_constraint_count(const Hull& h) {
  if (h.empty) {
    return 1;
  }
  const unsigned dimension = O::affine_dimension(h.dimension, h.bounds);
  const unsigned equations = h.dimension - dimension;
  if (!dimension) {
    return equations;
  }
  std::vector<Hull> facets;
  for (const auto& row : h.bounds) {
    auto face = h.bounds;
    auto reverse = row;
    for (auto& a : reverse.a) {
      a = -a;
    }
    reverse.b = -reverse.b;
    face.push_back(reverse);
    Hull active = from_rows(h.dimension, std::move(face));
    if (active.empty ||
        O::affine_dimension(h.dimension, active.bounds) + 1 != dimension) {
      continue;
    }
    if (std::none_of(facets.begin(), facets.end(), [&](const Hull& old) {
          return same(old, active);
        })) {
      facets.push_back(std::move(active));
    }
  }
  return PPL_Test::checked_integer_cast<unsigned>(equations + facets.size());
}
} // namespace Octagonal_Shape_Operation_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_OPERATION_ORACLE_HH)
