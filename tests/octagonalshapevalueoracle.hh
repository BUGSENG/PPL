/* Independent rational signed-normal models for octagonal values.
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

#ifndef PPL_TEST_OCTAGONAL_SHAPE_VALUE_ORACLE_HH
#define PPL_TEST_OCTAGONAL_SHAPE_VALUE_ORACLE_HH 1

#include "bdshapeconversionoracle.hh"
#include <optional>
#include <sstream>

namespace Octagonal_Shape_Value_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Linear;
using C::Range;
using V::congruence;
using V::constraint;
using V::constraints;
using V::expression;
using V::q;

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001159
  @verifies PPL-SPEC-001222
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
      for (int si : {-1, 1}) {
        for (int sj : {-1, 1}) {
          std::vector<int> a(n);
          a[i] = si;
          a[j] = sj;
          result.push_back(a);
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline mpq_class
decimal(std::string token) {
  if (token.find('/') != std::string::npos) {
    mpq_class q(token, 10);
    q.canonicalize();
    return q;
  }
  long exponent = 0;
  auto e = token.find_first_of("eE");
  if (e != std::string::npos) {
    exponent = std::stol(token.substr(e + 1));
    token.resize(e);
  }
  auto dot = token.find('.');
  if (dot != std::string::npos) {
    exponent -= long(token.size() - dot - 1);
    token.erase(dot, 1);
  }
  if (!token.empty() && token.front() == '+') {
    token.erase(0, 1);
  }
  mpz_class z(token, 10), scale;
  mpz_ui_pow_ui(scale.get_mpz_t(), 10, std::abs(exponent));
  mpq_class q = exponent < 0 ? mpq_class(z, scale) : mpq_class(z * scale);
  q.canonicalize();
  return q;
}

/*!
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
struct Observation {
  unsigned dimension = 0;
  bool marked_empty = false;
  Halfspaces rows;
};

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001160
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001206
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <class T>
Observation
observe(const Octagonal_Shape<T>& value) {
  std::ostringstream text;
  value.ascii_dump(text);
  std::istringstream in(text.str());
  Observation r;
  std::string word;
  unsigned matrix_dimension;
  if (!(in >> word >> r.dimension) || word != "space_dim") {
    throw std::logic_error("Octagonal dimension framing.");
  }
  for (unsigned k = 0; k < 3; ++k) {
    if (!(in >> word)) {
      throw std::logic_error("Octagonal status framing.");
    }
    r.marked_empty |= word == "+EM";
  }
  if (!(in >> matrix_dimension) || matrix_dimension != r.dimension) {
    throw std::logic_error("Octagonal matrix framing.");
  }
  for (unsigned i = 0; i < 2 * r.dimension; ++i) {
    for (unsigned j = 0; j < i + 2 - i % 2; ++j) {
      if (!(in >> word)) {
        throw std::logic_error("Octagonal matrix entry framing.");
      }
      if (word == "+inf") {
        continue;
      }
      Halfspace row{std::vector<mpq_class>(r.dimension), decimal(word),
                    false};
      row.a[j / 2] += (j % 2 ? -1 : 1);
      row.a[i / 2] -= (i % 2 ? -1 : 1);
      r.rows.push_back(row);
    }
  }
  if (r.marked_empty) {
    r.rows = {{std::vector<mpq_class>(r.dimension), -1, false}};
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001146
*/
inline Range
range(unsigned n, const Halfspaces& rows, const Linear& objective) {
  std::vector<mpq_class> a(n);
  for (unsigned i = 0; i < objective.a.size(); ++i) {
    a[i] = objective.a[i];
  }
  Range r = C::project(n, rows, a);
  if (!r.axis.lower_infinite) {
    r.axis.lower += objective.b;
  }
  if (!r.axis.upper_infinite) {
    r.axis.upper += objective.b;
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline bool
empty(unsigned n, const Halfspaces& rows) {
  return C::project(n, rows, std::vector<mpq_class>(n)).empty;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline bool
same(unsigned n, const Halfspaces& a, const Halfspaces& b) {
  return C::subset(n, a, b) && C::subset(n, b, a);
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
*/
inline unsigned
affine_dimension(unsigned n, const Halfspaces& rows) {
  if (empty(n, rows)) {
    return 0;
  }
  std::vector<std::vector<mpq_class>> equations;
  for (const auto& a : normals(n)) {
    std::vector<mpq_class> objective(a.begin(), a.end());
    const auto r = C::project(n, rows, objective);
    if (!r.axis.lower_infinite && !r.axis.upper_infinite &&
        r.axis.lower == r.axis.upper) {
      equations.push_back(objective);
    }
  }
  return n - V::rank(equations, n);
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001203
  @verifies PPL-SPEC-001206
*/
inline bool
member(const Halfspaces& rows, const std::vector<mpq_class>& point) {
  for (const auto& h : rows) {
    mpq_class v = 0;
    for (unsigned i = 0; i < point.size(); ++i) {
      v += h.a[i] * point[i];
    }
    if (v > h.b || (h.strict && v == h.b)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001174
*/
inline bool
bounded(unsigned n, const Halfspaces& rows) {
  if (empty(n, rows)) {
    return true;
  }
  for (unsigned i = 0; i < n; ++i) {
    Linear e{std::vector<int>(n), 0, 1};
    e.a[i] = 1;
    const auto r = range(n, rows, e);
    if (r.axis.lower_infinite || r.axis.upper_infinite) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001155
*/
inline bool
constrains(unsigned n, const Halfspaces& rows, unsigned v) {
  if (empty(n, rows)) {
    return true;
  }
  for (const auto& h : rows) {
    if (h.a[v] != 0) {
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
*/
inline Box_Set_Oracle::Product
scalar(const Range& range) {
  const auto& a = range.axis;
  return {{{a.lower_infinite, a.upper_infinite, a.lower, a.upper,
            a.lower_open, a.upper_open}},
          range.empty};
}

/*!
  @verifies PPL-SPEC-001157
*/
inline Poly_Con_Relation
constraint_relation(unsigned n, const Halfspaces& rows, const Linear& c) {
  return Box_Set_Oracle::constraint_relation(scalar(range(n, rows, c)), {1},
                                             0, c.relation);
}

/*!
  @verifies PPL-SPEC-001158
*/
inline Poly_Con_Relation
congruence_relation(unsigned n, const Halfspaces& rows, const Linear& c,
                    unsigned modulus) {
  return Box_Set_Oracle::congruence_relation(scalar(range(n, rows, c)), {1},
                                             0, modulus);
}

/*!
  @verifies PPL-SPEC-001159
*/
inline bool
subsumes(unsigned n, const Halfspaces& rows,
         const std::vector<int>& coordinates, unsigned divisor,
         unsigned kind) {
  if (empty(n, rows)) {
    return false;
  }
  std::vector<mpq_class> point(n);
  for (unsigned i = 0; i < coordinates.size(); ++i) {
    point[i] = q(coordinates[i], divisor);
  }
  if (kind < 2) {
    return member(rows, point);
  }
  for (const auto& h : rows) {
    mpq_class derivative = 0;
    for (unsigned i = 0; i < n; ++i) {
      derivative += h.a[i] * point[i];
    }
    if (kind == 3 ? derivative != 0 : derivative > 0) {
      return false;
    }
  }
  return true;
}

// This oracle is complete only when supplied a finite integer search box.
/*!
  @verifies PPL-SPEC-001155
*/
inline bool
integer_point(unsigned n, const Halfspaces& rows, int lower = -4,
              int upper = 4) {
  std::vector<mpq_class> point(n);
  const auto visit = [&](auto&& self, unsigned i) -> bool {
    if (i == n) {
      return member(rows, point);
    }
    for (int v = lower; v <= upper; ++v) {
      point[i] = v;
      if (self(self, i + 1)) {
        return true;
      }
    }
    return false;
  };
  return visit(visit, 0);
}

// Exhaust the independently projected integer coordinate box for bounded
// models.
/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
*/
inline bool
bounded_integer_point(unsigned n, const Halfspaces& rows) {
  if (empty(n, rows)) {
    return false;
  }
  std::vector<mpz_class> lower(n), upper(n);
  for (unsigned i = 0; i < n; ++i) {
    Linear objective{std::vector<int>(n), 0, 1};
    objective.a[i] = 1;
    const auto projection = range(n, rows, objective);
    const auto& axis = projection.axis;
    if (axis.lower_infinite || axis.upper_infinite) {
      throw std::logic_error("The integer-box oracle needs a bounded model.");
    }
    mpz_cdiv_q(lower[i].get_mpz_t(), axis.lower.get_num_mpz_t(),
               axis.lower.get_den_mpz_t());
    mpz_fdiv_q(upper[i].get_mpz_t(), axis.upper.get_num_mpz_t(),
               axis.upper.get_den_mpz_t());
    if (axis.lower_open && mpq_class(lower[i]) == axis.lower) {
      ++lower[i];
    }
    if (axis.upper_open && mpq_class(upper[i]) == axis.upper) {
      --upper[i];
    }
    if (lower[i] > upper[i]) {
      return false;
    }
  }
  std::vector<mpq_class> point(n);
  const auto visit = [&](auto&& self, unsigned i) -> bool {
    if (i == n) {
      return member(rows, point);
    }
    for (mpz_class value = lower[i]; value <= upper[i]; ++value) {
      point[i] = value;
      if (self(self, i + 1)) {
        return true;
      }
    }
    return false;
  };
  return visit(visit, 0);
}

/*!
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <class T>
Halfspaces
primitive_normalization(unsigned n, const std::vector<Linear>& rows) {
  Halfspaces result;
  for (const auto& h : V::halfspaces(n, rows)) {
    unsigned count = 0;
    mpq_class magnitude = 0;
    for (const auto& a : h.a) {
      if (a != 0) {
        ++count;
        magnitude = a < 0 ? -a : a;
      }
    }
    if (!count) {
      result.push_back(h);
      continue;
    }
    Halfspace normalized = h;
    for (auto& a : normalized.a) {
      a /= magnitude;
    }
    const mpq_class scale = count == 1 ? 2 : 1;
    normalized.b = C::upper_bound<T>(scale * h.b / magnitude) / scale;
    result.push_back(normalized);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
  @verifies PPL-SPEC-001159
*/
inline std::vector<std::vector<Linear>>
systems(unsigned n) {
  std::vector<std::vector<Linear>> r{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return r;
  }
  std::vector<int> x(n), nx(n);
  x[0] = 1;
  nx[0] = -1;
  r.push_back({{x, 2, 1}, {nx, 3, 1}});
  r.push_back({{x, 0, 0}});
  auto twice = x;
  twice[0] = 2;
  r.push_back({{twice, -1, 0}});
  r.push_back({{x, -1, 1}, {nx, 0, 1}});
  if (n > 1) {
    std::vector<int> y(n), ny(n);
    y[1] = 1;
    ny[1] = -1;
    for (int si : {-1, 1}) {
      for (int sj : {-1, 1}) {
        std::vector<int> a(n);
        a[0] = si;
        a[1] = sj;
        r.push_back(
          {{a, 1, 1}, {x, 2, 1}, {nx, 2, 1}, {y, 2, 1}, {ny, 2, 1}});
        r.push_back({{a, -1, 0}});
      }
    }
    auto two_y = y;
    two_y[1] = 2;
    r.push_back({{twice, -1, 0}, {two_y, 0, 0}});
    std::vector<int> sum(n), difference(n);
    sum[0] = sum[1] = 1;
    difference[0] = 1;
    difference[1] = -1;
    r.push_back({{sum, 0, 1}, {difference, 0, 1}, {nx, 0, 1}});
    if (n > 2) {
      std::vector<int> chain(n);
      chain[1] = chain[2] = 1;
      r.push_back({{sum, -1, 0}, {chain, 2, 0}, {x, 0, 0}});
    }
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
*/
inline std::vector<Linear>
objectives(unsigned n) {
  std::vector<Linear> r{{std::vector<int>(n), 0, 1},
                        {std::vector<int>(n), -2, 1}};
  for (auto a : normals(n)) {
    r.push_back({a, 1, 1});
  }
  if (n > 1) {
    std::vector<int> a(n);
    a[0] = 2;
    a[1] = 1;
    r.push_back({a, -1, 1});
  }
  return r;
}

/* @verifies PPL-SPEC-001158
   @verifies PPL-SPEC-001162
   @verifies PPL-SPEC-001163
   @verifies PPL-SPEC-001164
   @verifies PPL-SPEC-001165
   @verifies PPL-SPEC-001166 */
inline mpq_class
rational(Coefficient_traits::const_reference n,
         Coefficient_traits::const_reference d) {
  mpq_class r(C::integer(n), C::integer(d));
  r.canonicalize();
  return r;
}

/* @verifies PPL-SPEC-001158
   @verifies PPL-SPEC-001162
   @verifies PPL-SPEC-001163
   @verifies PPL-SPEC-001164
   @verifies PPL-SPEC-001165
   @verifies PPL-SPEC-001166 */
inline bool
coefficients_fit(const Halfspaces& rows, unsigned n) {
  return C::constraint_coefficients_fit(C::Hull{n, false, rows});
}

/*!
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001156
  @verifies PPL-SPEC-001159
  @verifies PPL-SPEC-001160
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
template <class T>
bool
matches(const Octagonal_Shape<T>& actual, unsigned n,
        const Halfspaces& expected) {
  const auto a = observe(actual);
  return actual.OK() && a.dimension == n && same(n, a.rows, expected);
}
} // namespace Octagonal_Shape_Value_Oracle
#endif // !defined(PPL_TEST_OCTAGONAL_SHAPE_VALUE_ORACLE_HH)
