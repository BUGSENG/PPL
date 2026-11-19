/* Independent support, integer-slice and wrapping evolution models.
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

#ifndef PPL_TEST_BD_SHAPE_EVOLUTION_ORACLE_HH
#define PPL_TEST_BD_SHAPE_EVOLUTION_ORACLE_HH 1

#include "bdshapeconvergenceoracle.hh"
#include "wrappingoracle.hh"
#include <functional>

namespace BD_Shape_Evolution_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace O = BD_Shape_Operation_Oracle;
namespace W = BD_Shape_Convergence_Oracle;
namespace M = Wrapping_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline mpz_class
floor(const mpq_class& q) {
  mpz_class z = q.get_num() / q.get_den();
  if (q < 0 && q.get_num() % q.get_den() != 0) {
    --z;
  }
  return z;
}

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline mpz_class
ceil(const mpq_class& q) {
  return -floor(mpq_class(-q));
}

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline Halfspaces
fixed(Halfspaces rows, unsigned n, unsigned i, const mpq_class& value) {
  Halfspace h{std::vector<mpq_class>(n), value, false};
  h.a[i] = 1;
  rows.push_back(h);
  h.a[i] = -1;
  h.b = -value;
  rows.push_back(h);
  return rows;
}

/*!
  @verifies PPL-SPEC-001128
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
  for (const auto& normal : C::normals(states.dimension)) {
    const auto p = W::support(states, normal), q = W::support(rates, normal);
    if (p && q && *q <= 0) {
      rows.push_back(
        {std::vector<mpq_class>(normal.begin(), normal.end()), *p, false});
    }
  }
  return C::projected_hull(states.dimension, rows);
}

// Positive common time uses displacement z=lambda*q and the same lambda in
// every rate row. Zero time is included separately by the state supports.
/*!
  @verifies PPL-SPEC-001128
*/
inline Hull
homogenized_time(const Hull& states, const Hull& rates) {
  const unsigned n = states.dimension, dimension = 3 * n + 1, t = 2 * n;
  if (n != rates.dimension) {
    throw std::invalid_argument("Different homogeneous-model dimensions.");
  }
  if (states.empty || rates.empty) {
    return {n, true, {}};
  }
  Halfspaces rows;
  for (const Halfspace& old : C::denotation(states)) {
    Halfspace h{std::vector<mpq_class>(dimension), old.b, old.strict};
    for (unsigned i = 0; i < n; ++i) {
      h.a[i] = old.a[i];
    }
    rows.push_back(h);
  }
  for (const Halfspace& old : C::denotation(rates)) {
    Halfspace h{std::vector<mpq_class>(dimension), 0, old.strict};
    for (unsigned i = 0; i < n; ++i) {
      h.a[n + i] = old.a[i];
    }
    h.a[t] = -old.b;
    rows.push_back(h);
  }
  Halfspace positive{std::vector<mpq_class>(dimension), 0, true};
  positive.a[t] = -1;
  rows.push_back(positive);
  for (unsigned i = 0; i < n; ++i) {
    Halfspace graph{std::vector<mpq_class>(dimension), 0, false};
    graph.a[i] = -1;
    graph.a[n + i] = -1;
    graph.a[t + 1 + i] = 1;
    rows.push_back(graph);
    for (auto& a : graph.a) {
      a = -a;
    }
    rows.push_back(graph);
  }
  Halfspaces result;
  for (const auto& normal : C::normals(n)) {
    std::vector<mpq_class> objective(dimension);
    for (unsigned i = 0; i < n; ++i) {
      objective[t + 1 + i] = normal[i];
    }
    const auto r = C::project(dimension, rows, objective);
    const auto zero = W::support(states, normal);
    if (!r.axis.upper_infinite && zero) {
      result.push_back({std::vector<mpq_class>(normal.begin(), normal.end()),
                        std::max(r.axis.upper, *zero), false});
    }
  }
  return C::projected_hull(n, result);
}

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
struct Slice {
  Halfspaces rows;
  std::vector<mpz_class> values;
};

// Every selected integer is enumerated; free coordinates remain exact real
// polyhedral fibers. Inputs to this oracle have bounded selected coordinates.
/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline std::vector<Slice>
integer_slices(const Hull& entry, const std::vector<unsigned>& selected) {
  std::vector<Slice> result;
  if (entry.empty) {
    return result;
  }
  std::vector<std::pair<mpz_class, mpz_class>> ranges;
  for (unsigned i : selected) {
    if (i >= entry.dimension) {
      throw std::invalid_argument("Large slice index.");
    }
    std::vector<mpq_class> axis(entry.dimension);
    axis[i] = 1;
    const auto r = C::project(entry.dimension, C::denotation(entry), axis);
    if (r.axis.lower_infinite || r.axis.upper_infinite) {
      throw std::invalid_argument("Unbounded finite-enumeration input.");
    }
    ranges.emplace_back(ceil(r.axis.lower), floor(r.axis.upper));
  }
  std::function<void(unsigned, Halfspaces, std::vector<mpz_class>)> enumerate;
  enumerate = [&](unsigned k, Halfspaces rows,
                  std::vector<mpz_class> values) {
    if (k == selected.size()) {
      if (!C::project(entry.dimension, rows,
                      std::vector<mpq_class>(entry.dimension))
             .empty) {
        result.push_back({std::move(rows), std::move(values)});
      }
      return;
    }
    const unsigned i = selected[k];
    for (mpz_class z = ranges[k].first; z <= ranges[k].second; ++z) {
      values[i] = z;
      enumerate(k + 1, fixed(rows, entry.dimension, i, mpq_class(z)), values);
    }
  };
  enumerate(0, C::denotation(entry), std::vector<mpz_class>(entry.dimension));
  return result;
}

/* @verifies PPL-SPEC-001130 */
inline bool
integer_restriction(const Hull& entry, const Halfspaces& actual,
                    const std::vector<unsigned>& selected) {
  if (!C::subset(entry.dimension, actual, C::denotation(entry))) {
    return false;
  }
  for (const Slice& slice : integer_slices(entry, selected)) {
    if (!C::subset(entry.dimension, slice.rows, actual)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001131
  @verifies PPL-SPEC-001225
*/
inline std::vector<Halfspaces>
wrapped_slices(const Hull& entry, const std::vector<unsigned>& selected,
               Bounded_Integer_Type_Width width,
               Bounded_Integer_Type_Representation repr,
               Bounded_Integer_Type_Overflow overflow,
               const Halfspaces& guard = {}) {
  std::vector<Halfspaces> result;
  const auto machine = M::machine_range(width, repr);
  for (const Slice& slice : integer_slices(entry, selected)) {
    Halfspaces free(slice.rows);
    for (auto& h : free) {
      for (unsigned i : selected) {
        h.b -= h.a[i] * slice.values[i];
        h.a[i] = 0;
      }
    }
    bool impossible = false;
    std::vector<std::vector<mpz_class>> choices;
    for (unsigned i : selected) {
      const mpz_class& z = slice.values[i];
      const bool inside = z >= machine.lower && z <= machine.upper;
      if (overflow == OVERFLOW_IMPOSSIBLE && !inside) {
        impossible = true;
        break;
      }
      choices.emplace_back();
      if (overflow == OVERFLOW_WRAPS) {
        choices.back().push_back(M::residue(z, width, repr));
      } else if (inside) {
        choices.back().push_back(z);
      } else {
        if (width != BITS_8) {
          throw std::invalid_argument(
            "Wide uncertainty needs an analytic model.");
        }
        for (mpz_class y = machine.lower.get_num(); y <= machine.upper; ++y) {
          choices.back().push_back(y);
        }
      }
    }
    if (impossible) {
      continue;
    }
    std::function<void(unsigned, Halfspaces)> outputs;
    outputs = [&](unsigned k, Halfspaces rows) {
      if (k == selected.size()) {
        rows.insert(rows.end(), guard.begin(), guard.end());
        if (!C::project(entry.dimension, rows,
                        std::vector<mpq_class>(entry.dimension))
               .empty) {
          result.push_back(std::move(rows));
        }
        return;
      }
      for (const mpz_class& y : choices[k]) {
        outputs(k + 1,
                fixed(rows, entry.dimension, selected[k], mpq_class(y)));
      }
    };
    outputs(0, std::move(free));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001225
*/
inline bool
wrapping(const Hull& entry, const Halfspaces& actual,
         const std::vector<unsigned>& selected,
         Bounded_Integer_Type_Width width,
         Bounded_Integer_Type_Representation repr,
         Bounded_Integer_Type_Overflow overflow,
         const Halfspaces& guard = {}) {
  for (const auto& slice :
       wrapped_slices(entry, selected, width, repr, overflow, guard)) {
    if (!C::subset(entry.dimension, slice, actual)) {
      return false;
    }
  }
  return true;
}
} // namespace BD_Shape_Evolution_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_EVOLUTION_ORACLE_HH)
