/* Independent rational models for bounded-difference values.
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

#ifndef PPL_TEST_BD_SHAPE_CONVERSION_ORACLE_HH
#define PPL_TEST_BD_SHAPE_CONVERSION_ORACLE_HH 1

#include "bdshapevalueoracle.hh"
#include <map>
#include <stdexcept>
#include <type_traits>

namespace BD_Shape_Conversion_Oracle {

using namespace Box_Refinement_Oracle;
/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
using Range = BD_Shape_Value_Oracle::Range;
/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
using Halfspaces = std::vector<Halfspace>;

/* @verifies PPL-SPEC-001072
   @verifies PPL-SPEC-001073
   @verifies PPL-SPEC-001075
   @verifies PPL-SPEC-001076 */
struct Hull {
  unsigned dimension;
  bool empty;
  Halfspaces bounds;
};

/*!
  @verifies PPL-SPEC-001154
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001206
*/
inline mpz_class
integer(Coefficient_traits::const_reference value) {
  mpz_class z;
  assign_r(z, value, ROUND_NOT_NEEDED);
  return z;
}

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline std::vector<std::vector<int>>
normals(unsigned n) {
  std::vector<std::vector<int>> result;
  for (unsigned i = 0; i < n; ++i) {
    for (int sign : {-1, 1}) {
      std::vector<int> a(n);
      a[i] = sign;
      result.push_back(a);
    }
  }
  for (unsigned i = 0; i < n; ++i) {
    for (unsigned j = i + 1; j < n; ++j) {
      for (int sign : {-1, 1}) {
        std::vector<int> a(n);
        a[i] = sign;
        a[j] = -sign;
        result.push_back(a);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline Halfspaces
parallel_tighten(const Halfspaces& source) {
  std::map<std::vector<mpq_class>, std::pair<mpq_class, bool>> rows;
  for (Halfspace h : source) {
    auto first = std::find_if(h.a.begin(), h.a.end(), [](const mpq_class& c) {
      return c != 0;
    });
    if (first == h.a.end()) {
      if (impossible(h)) {
        return {{h.a, -1, false}};
      }
      continue;
    }
    const mpq_class scale = *first < 0 ? -*first : *first;
    for (auto& c : h.a) {
      c /= scale;
    }
    h.b /= scale;
    auto entry = rows.find(h.a);
    if (entry == rows.end() || h.b < entry->second.first) {
      rows[h.a] = {h.b, h.strict};
    } else if (h.b == entry->second.first) {
      entry->second.second = entry->second.second || h.strict;
    }
  }
  Halfspaces result;
  for (const auto& row : rows) {
    result.push_back({row.first, row.second.first, row.second.second});
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline Range
project(unsigned n, Halfspaces hs, const std::vector<mpq_class>& objective) {
  for (auto& h : hs) {
    h.a.resize(n + 1);
  }
  Halfspace graph{std::vector<mpq_class>(n + 1), 0, false};
  for (unsigned i = 0; i < n; ++i) {
    graph.a[i] = -objective[i];
  }
  graph.a[n] = 1;
  hs.push_back(graph);
  for (auto& a : graph.a) {
    a = -a;
  }
  hs.push_back(graph);
  for (unsigned i = 0; i < n; ++i) {
    hs = parallel_tighten(eliminate(hs, i));
  }
  Range result;
  for (const auto& h : hs) {
    if (impossible(h)) {
      result.empty = true;
      return result;
    }
    if (h.a[n] == 0) {
      continue;
    }
    Axis bound;
    const mpq_class cutoff = h.b / h.a[n];
    if (h.a[n] > 0) {
      bound.upper_infinite = false;
      bound.upper = cutoff;
      bound.upper_open = h.strict;
    } else {
      bound.lower_infinite = false;
      bound.lower = cutoff;
      bound.lower_open = h.strict;
    }
    result.axis = intersect(result.axis, bound);
  }
  result.empty = Box_Refinement_Oracle::empty(result.axis);
  return result;
}

/*!
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
  @verifies PPL-SPEC-001225
*/
inline Halfspaces
observe(const Constraint_System& cs) {
  Halfspaces result;
  for (const Constraint& c : cs) {
    Halfspace h{std::vector<mpq_class>(cs.space_dimension()),
                mpq_class(integer(c.inhomogeneous_term())),
                c.is_strict_inequality()};
    for (unsigned i = 0; i < h.a.size(); ++i) {
      h.a[i] = -integer(c.coefficient(Variable(i)));
    }
    result.push_back(h);
    if (c.is_equality()) {
      for (auto& a : h.a) {
        a = -a;
      }
      h.b = -h.b;
      result.push_back(h);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001104
  @verifies PPL-SPEC-001107
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline bool
subset(unsigned n, const Halfspaces& source, const Halfspaces& target) {
  for (const Halfspace& h : target) {
    const Range r = project(n, source, h.a);
    if (r.empty) {
      continue;
    }
    if (r.axis.upper_infinite || r.axis.upper > h.b ||
        (r.axis.upper == h.b && h.strict && !r.axis.upper_open)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline Halfspaces
denotation(const Hull& h) {
  return h.empty
           ? Halfspaces{{std::vector<mpq_class>(h.dimension), -1, false}}
           : h.bounds;
}

/*!
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
*/
inline Hull
projected_hull(unsigned n, const Halfspaces& source) {
  Hull result{n, project(n, source, std::vector<mpq_class>(n)).empty, {}};
  if (result.empty) {
    return result;
  }
  for (const auto& normal : normals(n)) {
    const std::vector<mpq_class> a(normal.begin(), normal.end());
    const Range r = project(n, source, a);
    if (!r.axis.upper_infinite) {
      result.bounds.push_back({a, r.axis.upper, false});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001076
*/
inline Hull
projected_hull(unsigned n, const std::vector<Linear>& rows) {
  return projected_hull(n, BD_Shape_Value_Oracle::halfspaces(n, rows));
}

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline mpq_class
power_of_two(int exponent) {
  mpz_class z = 1;
  z <<= std::abs(exponent);
  return exponent < 0 ? mpq_class(1, z) : mpq_class(z);
}

// Native integral WRD storage reserves max for +infinity; signed min and
// min+1 denote -infinity and NaN.  Unsigned storage reserves its top three
// values instead.  The mathematical test model admits only finite results.
/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <typename T>
mpz_class
finite_integer_minimum() {
  static_assert(std::numeric_limits<T>::is_integer &&
                std::numeric_limits<T>::is_bounded);
  static_assert(std::numeric_limits<T>::digits <= 64);
  if constexpr (std::numeric_limits<T>::is_signed) {
    return mpz_class(std::to_string(static_cast<long long>(
                                      std::numeric_limits<T>::lowest()))
                       .c_str()) +
           2;
  } else {
    return 0;
  }
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <typename T>
mpz_class
finite_integer_maximum() {
  static_assert(std::numeric_limits<T>::is_integer &&
                std::numeric_limits<T>::is_bounded);
  static_assert(std::numeric_limits<T>::digits <= 64);
  if constexpr (std::numeric_limits<T>::is_signed) {
    return mpz_class(std::to_string(
                       static_cast<long long>(std::numeric_limits<T>::max()))
                       .c_str()) -
           1;
  } else {
    return mpz_class(std::to_string(static_cast<unsigned long long>(
                                      std::numeric_limits<T>::max()))
                       .c_str()) -
           3;
  }
}

// The binade model below admits zero and normal finite binary magnitudes.
// Subnormal magnitudes and overflow are rejected explicitly: this oracle
// does not silently use an unbounded-exponent grid for native arithmetic.
/*!
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <typename T>
mpq_class
upper_bound(const mpq_class& value) {
  if constexpr (std::numeric_limits<T>::is_integer) {
    mpz_class z;
    mpz_cdiv_q(z.get_mpz_t(), value.get_num_mpz_t(), value.get_den_mpz_t());
    if constexpr (std::numeric_limits<T>::is_bounded) {
      if (z < finite_integer_minimum<T>() ||
          z > finite_integer_maximum<T>()) {
        throw std::range_error("Finite integral bound outside WRD storage.");
      }
    }
    return mpq_class(z);
  } else if constexpr (std::numeric_limits<T>::is_exact) {
    return value;
  } else {
    static_assert(std::numeric_limits<T>::radix == 2);
    if (value == 0) {
      return 0;
    }
    const mpq_class magnitude = value < 0 ? -value : value;
    const mpq_class minimum =
      power_of_two(std::numeric_limits<T>::min_exponent - 1);
    const mpq_class maximum =
      (2 - power_of_two(1 - std::numeric_limits<T>::digits)) *
      power_of_two(std::numeric_limits<T>::max_exponent - 1);
    if (magnitude < minimum || magnitude > maximum) {
      throw std::range_error("Bound outside finite-normal binary model.");
    }
    int exponent = int(mpz_sizeinbase(magnitude.get_num_mpz_t(), 2)) -
                   int(mpz_sizeinbase(magnitude.get_den_mpz_t(), 2));
    while (power_of_two(exponent) > magnitude) {
      --exponent;
    }
    while (power_of_two(exponent + 1) <= magnitude) {
      ++exponent;
    }
    const mpq_class step =
      power_of_two(exponent - std::numeric_limits<T>::digits + 1);
    const mpq_class scaled = value / step;
    mpz_class mantissa;
    mpz_cdiv_q(mantissa.get_mpz_t(), scaled.get_num_mpz_t(),
               scaled.get_den_mpz_t());
    const mpq_class result = mpq_class(mantissa) * step;
    if (result > maximum || result < -maximum) {
      throw std::range_error("Outward bound exceeds finite binary range.");
    }
    return result;
  }
}

/*!
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
*/
template <typename T>
Hull
converted(Hull h) {
  for (auto& b : h.bounds) {
    b.b = upper_bound<T>(b.b);
  }
  return h;
}

// Constraint exports encode each primitive bound n/d with integer
// coefficients d and n.  Their exact ratios must fit the configured
// Coefficient profile independently of the matrix's boundary type.
/*!
  @verifies PPL-SPEC-001096
  @verifies PPL-SPEC-001097
  @verifies PPL-SPEC-001098
  @verifies PPL-SPEC-001100
  @verifies PPL-SPEC-001101
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
*/
inline bool
constraint_coefficients_fit(const Hull& h) {
  if constexpr (!std::numeric_limits<Coefficient>::is_bounded) {
    return true;
  } else {
    const mpz_class minimum =
      integer(std::numeric_limits<Coefficient>::min());
    const mpz_class maximum =
      integer(std::numeric_limits<Coefficient>::max());
    for (const Halfspace& row : h.bounds) {
      const mpz_class numerator = row.b.get_num(),
                      denominator = row.b.get_den();
      if (numerator < minimum || numerator > maximum ||
          denominator > maximum) {
        return false;
      }
      for (const mpq_class& a : row.a) {
        const mpq_class coefficient = a * denominator;
        if (coefficient.get_den() != 1 || coefficient < minimum ||
            coefficient > maximum) {
          return false;
        }
      }
    }
    return true;
  }
}

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
*/
inline unsigned
affine_dimension(const Hull& h) {
  if (h.empty) {
    return 0;
  }
  std::vector<std::vector<mpq_class>> equations;
  for (const auto& normal : normals(h.dimension)) {
    std::vector<mpq_class> objective(normal.begin(), normal.end());
    const Range r = project(h.dimension, h.bounds, objective);
    if (!r.axis.lower_infinite && !r.axis.upper_infinite &&
        r.axis.lower == r.axis.upper) {
      equations.push_back(objective);
    }
  }
  return h.dimension - BD_Shape_Value_Oracle::rank(equations, h.dimension);
}

/* @verifies PPL-SPEC-001072
   @verifies PPL-SPEC-001073
   @verifies PPL-SPEC-001075
   @verifies PPL-SPEC-001076 */
template <typename T>
bool
matches(const BD_Shape<T>& value, const Hull& expected) {
  if (!value.OK() || value.space_dimension() != expected.dimension ||
      value.affine_dimension() != affine_dimension(expected)) {
    return false;
  }
  const auto actual = observe(value.constraints()),
             wanted = denotation(expected);
  return subset(expected.dimension, actual, wanted) &&
         subset(expected.dimension, wanted, actual);
}

/*!
  @verifies PPL-SPEC-001073
  @verifies PPL-SPEC-001131
*/
template <typename T>
bool
encloses(const BD_Shape<T>& value, const Hull& source) {
  return value.OK() && value.space_dimension() == source.dimension &&
         subset(source.dimension, denotation(source),
                observe(value.constraints()));
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
enum Kind {
  POINT,
  CLOSURE,
  RAY,
  LINE,
  PARAMETER
};

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
struct Vector {
  Kind kind;
  std::vector<int> coordinates;
  unsigned divisor = 1;
};

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
inline Linear_Expression
expression(const Vector& v) {
  return Box_Refinement_Oracle::expression({v.coordinates, 0, 0});
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001162
*/
inline Generator_System
generators(unsigned n, const std::vector<Vector>& vectors) {
  Generator_System result;
  result.set_space_dimension(n);
  for (const Vector& v : vectors) {
    const auto e = expression(v);
    result.insert(v.kind == POINT     ? point(e, v.divisor)
                  : v.kind == CLOSURE ? closure_point(e, v.divisor)
                  : v.kind == RAY     ? ray(e)
                                      : line(e));
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001075
  @verifies PPL-SPEC-001165
*/
inline Grid
grid(unsigned n, const std::vector<Vector>& vectors) {
  Grid_Generator_System result(n);
  for (const Vector& v : vectors) {
    const auto e = expression(v);
    result.insert(v.kind == POINT  ? grid_point(e, v.divisor)
                  : v.kind == LINE ? grid_line(e)
                                   : parameter(e, v.divisor));
  }
  return Grid(result);
}

/*!
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001165
*/
inline mpq_class
dot(const std::vector<int>& a, const Vector& v) {
  mpq_class result = 0;
  for (unsigned i = 0; i < a.size(); ++i) {
    result += mpq_class(a[i]) *
              q(i < v.coordinates.size() ? v.coordinates[i] : 0, v.divisor);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001072
  @verifies PPL-SPEC-001075
*/
inline Hull
generator_hull(unsigned n, const std::vector<Vector>& vectors,
               bool lattice = false) {
  Hull result{n, vectors.empty(), {}};
  if (result.empty) {
    return result;
  }
  if (std::none_of(vectors.begin(), vectors.end(), [](const Vector& v) {
        return v.kind == POINT;
      })) {
    throw std::invalid_argument(
      "The independent generator model needs a point.");
  }
  for (const auto& normal : normals(n)) {
    bool first = true, unbounded = false;
    mpq_class bound = 0;
    for (const Vector& v : vectors) {
      const mpq_class d = dot(normal, v);
      if (v.kind == POINT || v.kind == CLOSURE) {
        if (first) {
          bound = d;
          first = false;
        } else if (lattice) {
          unbounded = unbounded || d != bound;
        } else if (d > bound) {
          bound = d;
        }
      } else {
        unbounded = unbounded || (lattice          ? d != 0
                                  : v.kind == LINE ? d != 0
                                                   : d > 0);
      }
    }
    if (first) {
      throw std::invalid_argument(
        "The independent generator model needs a point.");
    }
    if (!unbounded) {
      result.bounds.push_back(
        {std::vector<mpq_class>(normal.begin(), normal.end()), bound, false});
    }
  }
  return result;
}
} // namespace BD_Shape_Conversion_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_CONVERSION_ORACLE_HH)
