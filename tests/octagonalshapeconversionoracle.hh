/* Independent rational signed-support models for octagonal conversions.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_CONVERSION_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_CONVERSION_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "octagonalshapevalueoracle.hh"

namespace Octagonal_Shape_Conversion_Oracle {

namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Linear;
using C::Vector;

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
struct Hull {
  unsigned dimension;
  bool empty;
  Halfspaces bounds;
};

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
inline Halfspaces
denotation(const Hull& h) {
  return h.empty
           ? Halfspaces{{std::vector<mpq_class>(h.dimension), -1, false}}
           : h.bounds;
}

// Every primitive is derived from the original real conjunction; unary
// doubling belongs to the target format, not to source approximation.
/*!
  @verifies PPL-SPEC-001163
*/
template <class T>
Hull
hull(unsigned n, const Halfspaces& source) {
  Hull h{n, O::empty(n, source), {}};
  if (h.empty) {
    return h;
  }
  for (const auto& a : O::normals(n)) {
    const std::vector<mpq_class> normal(a.begin(), a.end());
    const auto r = C::project(n, source, normal);
    if (r.axis.upper_infinite) {
      continue;
    }
    const bool unary = std::count_if(a.begin(), a.end(), [](int v) {
                         return v != 0;
                       }) == 1;
    const mpq_class scale = unary ? 2 : 1;
    h.bounds.push_back(
      {normal, C::upper_bound<T>(scale * r.axis.upper) / scale, false});
  }
  return h;
}

// Generator/lattice support uses scalar products and recession signs,
// independently of constraint extraction or closure caches.
/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001165
*/
template <class T>
Hull
generated(unsigned n, const std::vector<Vector>& source, bool grid = false) {
  Hull h{n, source.empty(), {}};
  if (h.empty) {
    return h;
  }
  if (std::none_of(source.begin(), source.end(), [](const Vector& v) {
        return v.kind == C::POINT;
      })) {
    throw std::invalid_argument("A nonempty generator model needs a point.");
  }
  for (const auto& normal : O::normals(n)) {
    bool first = true, unbounded = false;
    mpq_class maximum = 0;
    for (const auto& vector : source) {
      const mpq_class scalar = C::dot(normal, vector);
      if (vector.kind == C::POINT || vector.kind == C::CLOSURE) {
        if (first) {
          maximum = scalar;
          first = false;
        } else if (grid) {
          unbounded |= scalar != maximum;
        } else if (scalar > maximum) {
          maximum = scalar;
        }
      } else {
        unbounded |=
          (grid || vector.kind == C::LINE) ? scalar != 0 : scalar > 0;
      }
    }
    const mpq_class scale = std::count_if(normal.begin(), normal.end(),
                                          [](int v) {
                                            return v != 0;
                                          }) == 1
                              ? 2
                              : 1;
    if (!unbounded) {
      h.bounds.push_back(
        {std::vector<mpq_class>(normal.begin(), normal.end()),
         C::upper_bound<T>(scale * maximum) / scale, false});
    }
  }
  return h;
}

/*!
  @verifies PPL-SPEC-001163
*/
template <class T>
bool
matches(const Octagonal_Shape<T>& actual, const Hull& expected) {
  const auto got = O::observe(actual);
  return actual.OK() && got.dimension == expected.dimension &&
         O::same(expected.dimension, got.rows, denotation(expected));
}

/*!
  @verifies PPL-SPEC-001163
*/
template <class T>
bool
encloses(const Octagonal_Shape<T>& actual, unsigned n,
         const Halfspaces& source) {
  const auto got = O::observe(actual);
  return actual.OK() && got.dimension == n && C::subset(n, source, got.rows);
}

/* @verifies PPL-SPEC-001162 */
inline Halfspaces
polyhedron(const Polyhedron& value) {
  return C::observe(value.constraints());
}

/*!
  @verifies PPL-SPEC-001162
*/
inline Halfspaces
generator_source(const Generator_System& value) {
  const NNC_Polyhedron p(value);
  return polyhedron(p);
}

// Decode the entry DBM without asking the source to compute a closure.
// Row i,column j is x_j-x_i<=b with x_0=0.
/*!
  @verifies PPL-SPEC-001166
*/
template <class T>
Halfspaces
difference_source(const BD_Shape<T>& value) {
  std::ostringstream text;
  value.ascii_dump(text);
  std::istringstream in(text.str());
  bool empty = false;
  std::string token;
  for (unsigned k = 0; k < 4; ++k) {
    if (!(in >> token)) {
      throw std::logic_error("Bounded-difference status framing.");
    }
    empty |= token == "+EM";
  }
  unsigned m;
  const unsigned n = PPL_Test::checked_integer_cast<unsigned>(value.space_dimension());
  if (!(in >> m) || m != n + 1) {
    throw std::logic_error("Bounded-difference matrix framing.");
  }
  Halfspaces rows;
  for (unsigned i = 0; i < m; ++i) {
    for (unsigned j = 0; j < m; ++j) {
      if (!(in >> token)) {
        throw std::logic_error("Bounded-difference entry framing.");
      }
      if (token == "+inf") {
        continue;
      }
      Halfspace row{std::vector<mpq_class>(n), O::decimal(token), false};
      if (i) {
        row.a[i - 1] -= 1;
      }
      if (j) {
        row.a[j - 1] += 1;
      }
      rows.push_back(row);
    }
  }
  return empty ? Halfspaces{{std::vector<mpq_class>(n), -1, false}} : rows;
}

// Read the authoritative current constraint rows without invoking source
// normalization or bounded-Coefficient invariant arithmetic.  Physical NNC
// rows include an epsilon coefficient; their public relation marker gives
// the original strictness, and the epsilon column is hidden from R^n.
/*!
  @verifies PPL-SPEC-001163
*/
inline Halfspaces
polyhedron_entry_rows(const Polyhedron& value) {
  std::ostringstream text;
  value.ascii_dump(text);
  std::istringstream in(text.str());
  std::string word;
  unsigned dimension;
  if (!(in >> word >> dimension) || word != "space_dim" ||
      dimension != value.space_dimension()) {
    throw std::logic_error("Polyhedral ambient dimension framing.");
  }
  bool current = false, marked_empty = false, zero_universe = false;
  for (unsigned k = 0; k < 10; ++k) {
    if (!(in >> word)) {
      throw std::logic_error("Polyhedral status framing.");
    }
    current |= word == "+CS";
    zero_universe |= word == "+ZE";
    marked_empty |= word == "+EM";
  }
  if (marked_empty) {
    return {{std::vector<mpq_class>(dimension), -1, false}};
  }
  if (zero_universe) {
    if (dimension != 0) {
      throw std::logic_error("Zero-dimensional universe status.");
    }
    return {};
  }
  // A valid source may discard its constraint cache. Only materialize
  // that dual view when no authoritative raw rows are available.
  if (!current) {
    return C::observe(value.constraints());
  }
  if (!(in >> word) || word != "con_sys" || !(in >> word) ||
      word != "(up-to-date)") {
    throw std::logic_error("The observed constraint system is not current.");
  }
  std::string topology, representation, sorted;
  if (!(in >> word >> topology) || word != "topology") {
    throw std::logic_error("Polyhedral topology framing.");
  }
  unsigned count, columns, pending;
  if (!(in >> count >> word >> columns >> representation >> sorted) ||
      word != "x" || columns != dimension || !(in >> word >> pending) ||
      word != "index_first_pending" || pending > count) {
    throw std::logic_error("Polyhedral constraint matrix framing.");
  }
  Halfspaces rows;
  for (unsigned k = 0; k < count; ++k) {
    unsigned size;
    if (!(in >> word >> size) || word != "size" ||
        size !=
          dimension + 1 + unsigned(topology == "NOT_NECESSARILY_CLOSED")) {
      throw std::logic_error("Polyhedral expression framing.");
    }
    std::vector<mpq_class> coefficients(size);
    for (auto& coefficient : coefficients) {
      if (!(in >> word)) {
        throw std::logic_error("Polyhedral coefficient framing.");
      }
      coefficient = O::decimal(word);
    }
    std::string relation, row_topology;
    if (!(in >> relation >> row_topology) ||
        (relation != "=" && relation != ">=" && relation != ">")) {
      throw std::logic_error("Polyhedral relation framing.");
    }
    Halfspace row{std::vector<mpq_class>(dimension), coefficients[0],
                  relation == ">"};
    for (unsigned i = 0; i < dimension; ++i) {
      row.a[i] = -coefficients[i + 1];
    }
    rows.push_back(row);
    if (relation == "=") {
      for (auto& coefficient : row.a) {
        coefficient = -coefficient;
      }
      row.b = -row.b;
      rows.push_back(row);
    }
  }
  return marked_empty
           ? Halfspaces{{std::vector<mpq_class>(dimension), -1, false}}
           : rows;
}

/*!
  @verifies PPL-SPEC-001163
*/
inline bool
polyhedron_preserved(const Polyhedron& value, unsigned n,
                     const Halfspaces& before) {
  const bool semantic = value.space_dimension() == n &&
                        O::same(n, before, polyhedron_entry_rows(value));
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    return semantic;
  } else {
    return semantic && value.OK();
  }
}
} // namespace Octagonal_Shape_Conversion_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_CONVERSION_ORACLE_HH)
