/* Independent set models for bounded-difference operations.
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

#ifndef PPL_TEST_BD_SHAPE_OPERATION_ORACLE_HH
#define PPL_TEST_BD_SHAPE_OPERATION_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "bdshapeconversionoracle.hh"
#include <functional>

namespace BD_Shape_Operation_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;
using C::Linear;

/*!
  @verifies PPL-SPEC-001098
*/
inline bool
feasible(unsigned n, const Halfspaces& rows) {
  return !C::project(n, rows, std::vector<mpq_class>(n)).empty;
}

/*!
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001128
*/
inline bool
equivalent(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    return false;
  }
  return C::subset(a.dimension, C::denotation(a), C::denotation(b)) &&
         C::subset(a.dimension, C::denotation(b), C::denotation(a));
}

/*!
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001122
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001126
  @verifies PPL-SPEC-001127
*/
inline Halfspaces
together(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  auto result = C::denotation(a);
  const auto second = C::denotation(b);
  result.insert(result.end(), second.begin(), second.end());
  return result;
}

/*!
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001101
*/
inline Hull
intersection(const Hull& a, const Hull& b) {
  return C::projected_hull(a.dimension, together(a, b));
}

/*!
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001100
*/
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
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
*/
inline Hull
upper_bound(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  if (a.empty) {
    return b;
  }
  if (b.empty) {
    return a;
  }
  Hull result{a.dimension, false, {}};
  for (const auto& normal : C::normals(a.dimension)) {
    const std::vector<mpq_class> objective(normal.begin(), normal.end());
    const auto first = C::project(a.dimension, a.bounds, objective);
    const auto second = C::project(b.dimension, b.bounds, objective);
    if (!first.axis.upper_infinite && !second.axis.upper_infinite) {
      result.bounds.push_back(
        {objective, std::max(first.axis.upper, second.axis.upper), false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001098
*/
inline bool
union_exact(const Hull& a, const Hull& b) {
  const Hull hull = upper_bound(a, b);
  if (a.empty || b.empty || a.bounds.empty() || b.bounds.empty()) {
    return true;
  }
  for (const Halfspace& left : a.bounds) {
    for (const Halfspace& right : b.bounds) {
      Halfspaces gap = hull.bounds;
      gap.push_back(complement(left));
      gap.push_back(complement(right));
      if (feasible(a.dimension, gap)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001100
*/
inline Hull
difference(const Hull& a, const Hull& b) {
  if (a.dimension != b.dimension) {
    throw std::invalid_argument("Different model dimensions.");
  }
  if (a.empty || b.empty) {
    return a;
  }
  Hull result{a.dimension, true, {}};
  for (const Halfspace& row : b.bounds) {
    Halfspaces piece = a.bounds;
    piece.push_back(complement(row));
    const Hull branch = C::projected_hull(a.dimension, piece);
    result = upper_bound(result, branch);
  }
  return result;
}

/* @verifies PPL-SPEC-001094 */
inline Hull
forget(const Hull& entry, const std::vector<unsigned>& coordinates) {
  Halfspaces rows = C::denotation(entry);
  for (unsigned index : coordinates) {
    if (index >= entry.dimension) {
      throw std::invalid_argument("Invalid model coordinate.");
    }
    rows = C::parallel_tighten(C::eliminate(rows, index));
  }
  return C::projected_hull(entry.dimension, rows);
}

/*!
  @verifies PPL-SPEC-001128
*/
inline bool
supported(const Linear& row) {
  unsigned count = 0;
  int first = 0;
  for (int a : row.a) {
    if (a) {
      ++count;
      if (count == 1) {
        first = a;
      } else if (count > 2 || mpz_class(a) != -mpz_class(first)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001128
*/
template <typename T>
Halfspaces
normalized(const Linear& raw, bool ignore_unsupported = false,
           bool relax_strict = false) {
  if (!supported(raw)) {
    if (ignore_unsupported) {
      return {};
    }
    throw std::invalid_argument("Unsupported model descriptor.");
  }
  bool constant = std::none_of(raw.a.begin(), raw.a.end(), [](int a) {
    return a != 0;
  });
  if (!constant && raw.relation == 2 && !relax_strict) {
    throw std::invalid_argument("Nonconstant strict model descriptor.");
  }
  auto rows = V::halfspaces(PPL_Test::checked_integer_cast<unsigned>(raw.a.size()), {raw});
  for (Halfspace& row : rows) {
    const auto first =
      std::find_if(row.a.begin(), row.a.end(), [](const mpq_class& a) {
        return a != 0;
      });
    if (first == row.a.end()) {
      continue;
    }
    const mpq_class scale = *first < 0 ? -*first : *first;
    for (auto& a : row.a) {
      a /= scale;
    }
    row.b = C::upper_bound<T>(row.b / scale);
    row.strict = false;
  }
  return rows;
}

/*!
  @verifies PPL-SPEC-001128
*/
template <typename T>
Hull
conjoin(const Hull& entry, const Linear& raw, bool ignore_unsupported = false,
        bool relax_strict = false) {
  if (raw.a.size() > entry.dimension) {
    throw std::invalid_argument("Large model descriptor.");
  }
  Halfspaces rows = C::denotation(entry);
  auto added = normalized<T>(raw, ignore_unsupported, relax_strict);
  for (auto& row : added) {
    row.a.resize(entry.dimension);
  }
  rows.insert(rows.end(), added.begin(), added.end());
  return C::projected_hull(entry.dimension, rows);
}

/*!
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001099
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001120
  @verifies PPL-SPEC-001124
  @verifies PPL-SPEC-001127
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001131
*/
template <typename T>
Hull
conjunction(unsigned n, const std::vector<Linear>& raw) {
  Hull result{n, false, {}};
  for (const auto& row : raw) {
    result = conjoin<T>(result, row);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001099
*/
inline bool
member(const Hull& hull, const std::vector<mpq_class>& value) {
  if (hull.empty) {
    return false;
  }
  if (value.size() != hull.dimension) {
    throw std::invalid_argument("Different model valuation dimension.");
  }
  for (const Halfspace& row : hull.bounds) {
    mpq_class sum = 0;
    for (unsigned i = 0; i < hull.dimension; ++i) {
      sum += row.a[i] * value[i];
    }
    if (sum > row.b || (sum == row.b && row.strict)) {
      return false;
    }
  }
  return true;
}

// This finite integer oracle explicitly admits bounded hulls within [-32,32].
// It enumerates the entire integer candidate, never just a sample of points.
/*!
  @verifies PPL-SPEC-001099
*/
inline bool
integer_union_exact(const Hull& a, const Hull& b) {
  for (const Hull* operand : {&a, &b}) {
    for (const Halfspace& row : operand->bounds) {
      if (row.b.get_den() != 1) {
        throw std::invalid_argument("Nonintegral model bounds.");
      }
    }
  }
  const Hull hull = upper_bound(a, b);
  if (hull.empty) {
    return true;
  }
  std::vector<long> lower(hull.dimension), upper(hull.dimension);
  for (unsigned i = 0; i < hull.dimension; ++i) {
    std::vector<mpq_class> unit(hull.dimension);
    unit[i] = 1;
    const auto range = C::project(hull.dimension, hull.bounds, unit);
    if (range.axis.lower_infinite || range.axis.upper_infinite) {
      throw std::range_error("Unbounded integer model range.");
    }
    mpz_class lo, hi;
    mpz_cdiv_q(lo.get_mpz_t(), range.axis.lower.get_num_mpz_t(),
               range.axis.lower.get_den_mpz_t());
    mpz_fdiv_q(hi.get_mpz_t(), range.axis.upper.get_num_mpz_t(),
               range.axis.upper.get_den_mpz_t());
    if (lo < -32 || hi > 32) {
      throw std::range_error("Large integer model range.");
    }
    lower[i] = lo.get_si();
    upper[i] = hi.get_si();
  }
  std::vector<mpq_class> value(hull.dimension);
  std::function<bool(unsigned)> visit = [&](unsigned i) {
    if (i == hull.dimension) {
      return !member(hull, value) || member(a, value) || member(b, value);
    }
    for (long v = lower[i]; v <= upper[i]; ++v) {
      value[i] = v;
      if (!visit(i + 1)) {
        return false;
      }
    }
    return true;
  };
  return visit(0);
}

// In a closed polyhedron a minimum description consists of an independent
// affine equation basis plus one inequality per distinct relative facet.
/*!
  @verifies PPL-SPEC-001101
*/
inline unsigned
minimum_constraint_count(const Hull& hull) {
  if (hull.empty) {
    return 1;
  }
  const unsigned dimension = C::affine_dimension(hull);
  const unsigned equations = hull.dimension - dimension;
  if (dimension == 0) {
    return equations;
  }
  std::vector<Hull> facets;
  for (Halfspace row : hull.bounds) {
    Halfspaces face = hull.bounds;
    for (auto& a : row.a) {
      a = -a;
    }
    row.b = -row.b;
    face.push_back(row);
    const Hull active = C::projected_hull(hull.dimension, face);
    if (active.empty || C::affine_dimension(active) + 1 != dimension) {
      continue;
    }
    if (std::none_of(facets.begin(), facets.end(), [&](const Hull& old) {
          return equivalent(old, active);
        })) {
      facets.push_back(active);
    }
  }
  return PPL_Test::checked_integer_cast<unsigned>(equations + facets.size());
}
} // namespace BD_Shape_Operation_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_OPERATION_ORACLE_HH)
