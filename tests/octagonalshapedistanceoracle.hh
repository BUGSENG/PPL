/* Independent rational models for octagonal bound tuples.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_DISTANCE_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_DISTANCE_ORACLE_HH 1

#include "octagonalshapevalueoracle.hh"
#include "bdshapedistanceoracle.hh"

namespace Octagonal_Shape_Distance_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
namespace Q = Octagonal_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using BD_Shape_Distance_Oracle::Norms;

/*!
  @verifies PPL-SPEC-001230
*/
template <class T>
bool
result_bound(const Checked_Number<T, Extended_Number_Policy>& value,
             const Norms& expected, unsigned metric, Rounding_Dir dir,
             bool exact_linear = false) {
  // An overflowed workspace or final conversion may still give a valid
  // upward infinity for a finite norm; directed approximation need not be
  // the tightest representable result. Exact-work controls remain stricter.
  if (!expected.infinite && is_plus_infinity(value)) {
    return round_up(dir) && !exact_linear;
  }
  return BD_Shape_Distance_Oracle::result_bound(value, expected, metric, dir,
                                                exact_linear);
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
struct Table {
  unsigned dimension = 0;
  bool marked_empty = false;
  std::vector<std::optional<mpq_class>> entries;
};

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline unsigned
row_size(unsigned row) {
  return row + 2 - row % 2;
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline std::vector<mpq_class>
normal(unsigned n, unsigned row, unsigned column) {
  std::vector<mpq_class> a(n);
  a[column / 2] += column % 2 ? -1 : 1;
  a[row / 2] -= row % 2 ? -1 : 1;
  return a;
}

/*!
  @verifies PPL-SPEC-001230
*/
template <class T>
Table
observe(const Octagonal_Shape<T>& value) {
  std::ostringstream output;
  value.ascii_dump(output);
  std::istringstream input(output.str());
  Table result;
  std::string word;
  if (!(input >> word >> result.dimension) || word != "space_dim") {
    throw std::logic_error("Octagonal distance dimension framing.");
  }
  for (unsigned k = 0; k < 3; ++k) {
    if (!(input >> word)) {
      throw std::logic_error("Octagonal distance status framing.");
    }
    result.marked_empty |= word == "+EM";
  }
  unsigned matrix_dimension;
  if (!(input >> matrix_dimension) || matrix_dimension != result.dimension) {
    throw std::logic_error("Octagonal distance matrix framing.");
  }
  result.entries.resize(2 * result.dimension * (result.dimension + 1));
  for (auto& entry : result.entries) {
    if (!(input >> word)) {
      throw std::logic_error("Octagonal distance coefficient framing.");
    }
    if (word != "+inf") {
      entry = Q::decimal(word);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001025
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
inline Halfspaces
meaning(const Table& table) {
  if (table.marked_empty) {
    return {{std::vector<mpq_class>(table.dimension), -1, false}};
  }
  Halfspaces rows;
  unsigned k = 0;
  for (unsigned i = 0; i < 2 * table.dimension; ++i) {
    for (unsigned j = 0; j < row_size(i); ++j, ++k) {
      if (table.entries[k]) {
        rows.push_back(
          {normal(table.dimension, i, j), *table.entries[k], false});
      }
    }
  }
  return rows;
}

/* @verifies PPL-SPEC-001230 */
inline bool
empty(const Table& table) {
  return C::project(table.dimension, meaning(table),
                    std::vector<mpq_class>(table.dimension))
    .empty;
}

/* @verifies PPL-SPEC-001230 */
inline Table
canonical(unsigned n, const Halfspaces& rows) {
  Table result{n, C::project(n, rows, std::vector<mpq_class>(n)).empty,
               std::vector<std::optional<mpq_class>>(2 * n * (n + 1))};
  if (result.marked_empty) {
    return result;
  }
  unsigned k = 0;
  for (unsigned i = 0; i < 2 * n; ++i) {
    for (unsigned j = 0; j < row_size(i); ++j, ++k) {
      if (i != j) {
        const auto bound = C::project(n, rows, normal(n, i, j));
        if (!bound.axis.upper_infinite) {
          result.entries[k] = bound.axis.upper;
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001230
*/
inline Table
canonical(const Table& table) {
  return canonical(table.dimension, meaning(table));
}

/*!
  @verifies PPL-SPEC-001230
*/
inline bool
same_set(const Table& x, const Table& y) {
  return x.dimension == y.dimension &&
         C::subset(x.dimension, meaning(x), meaning(y)) &&
         C::subset(x.dimension, meaning(y), meaning(x));
}

/*!
  @verifies PPL-SPEC-001230
*/
inline bool
same_table(const Table& x, const Table& y) {
  return x.dimension == y.dimension && empty(x) == empty(y) &&
         (empty(x) || x.entries == y.entries);
}

/*!
  @verifies PPL-SPEC-001230
*/
inline Norms
norms(const Table& x, const Table& y) {
  Norms result;
  if (x.dimension != y.dimension) {
    result.compatible = false;
    return result;
  }
  const bool xe = empty(x), ye = empty(y);
  if (xe || ye) {
    result.infinite = xe != ye;
    return result;
  }
  // This is the physical tuple: each signed binary normal occurs once and
  // unary normals retain their coefficient2. Matching diagonal infinities
  // add no difference, just as any other pair of unbounded coordinates.
  for (std::size_t k = 0; k < x.entries.size(); ++k) {
    const auto& a = x.entries[k];
    const auto& b = y.entries[k];
    if (bool(a) != bool(b)) {
      result.infinite = true;
      return result;
    }
    if (a) {
      mpq_class delta = *a - *b;
      if (delta < 0) {
        delta = -delta;
      }
      result.sum += delta;
      result.squares += delta * delta;
      if (delta > result.maximum) {
        result.maximum = delta;
      }
    }
  }
  return result;
}
} // namespace Octagonal_Shape_Distance_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_DISTANCE_ORACLE_HH)
