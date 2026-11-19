/* Independent rational models for bounded-difference affine transfers.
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

#ifndef PPL_TEST_BD_SHAPE_AFFINE_ORACLE_HH
#define PPL_TEST_BD_SHAPE_AFFINE_ORACLE_HH 1

#include "bdshapeconversionoracle.hh"

namespace BD_Shape_Affine_Oracle {

namespace C = BD_Shape_Conversion_Oracle;
namespace V = BD_Shape_Value_Oracle;
using C::Halfspace;
using C::Halfspaces;
using C::Hull;
using V::Linear;

/*!
  @verifies PPL-SPEC-001119
*/
inline Relation_Symbol
reverse(Relation_Symbol r) {
  return r == LESS_OR_EQUAL      ? GREATER_OR_EQUAL
         : r == GREATER_OR_EQUAL ? LESS_OR_EQUAL
                                 : r;
}

/*!
  @verifies PPL-SPEC-001119
*/
inline Linear
compare(std::vector<int> a, int b, Relation_Symbol rel) {
  if (rel == LESS_OR_EQUAL) {
    for (int& value : a) {
      value = -value;
    }
    b = -b;
  }
  return {a, b, rel == EQUAL ? 0U : 1U};
}

/*!
  @verifies PPL-SPEC-001119
*/
inline std::vector<Linear>
frame(unsigned n, const std::vector<bool>& changed) {
  std::vector<Linear> result;
  for (unsigned j = 0; j < n; ++j) {
    if (!changed[j]) {
      std::vector<int> a(2 * n);
      a[j] = -1;
      a[n + j] = 1;
      result.push_back({a, 0, 0});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001119
*/
inline Linear
variable_relation(unsigned n, unsigned k, const Linear& e, int denominator,
                  Relation_Symbol rel) {
  std::vector<int> a(2 * n);
  a[n + k] = denominator;
  for (unsigned j = 0; j < n; ++j) {
    a[j] = -e.a[j];
  }
  return compare(a, -e.b, denominator < 0 ? reverse(rel) : rel);
}

/*!
  @verifies PPL-SPEC-001119
*/
inline Halfspaces
transfer(unsigned n, const Halfspaces& entry,
         const std::vector<Linear>& relation, bool backward) {
  Halfspaces joined = V::halfspaces(2 * n, relation);
  for (const Halfspace& h : entry) {
    Halfspace lifted{std::vector<mpq_class>(2 * n), h.b, h.strict};
    for (unsigned j = 0; j < n; ++j) {
      lifted.a[(backward ? n : 0) + j] = h.a[j];
    }
    joined.push_back(lifted);
  }
  for (unsigned j = 0; j < n; ++j) {
    joined =
      C::parallel_tighten(C::eliminate(joined, (backward ? n : 0) + j));
  }
  for (Halfspace& h : joined) {
    std::vector<mpq_class> a(n);
    for (unsigned j = 0; j < n; ++j) {
      a[j] = h.a[(backward ? 0 : n) + j];
    }
    h.a = a;
  }
  return C::parallel_tighten(joined);
}

/*!
  @verifies PPL-SPEC-001119
*/
inline Halfspaces
transfer(unsigned n, const std::vector<Linear>& entry,
         const std::vector<Linear>& relation, bool backward) {
  return transfer(n, V::halfspaces(n, entry), relation, backward);
}

/*!
  @verifies PPL-SPEC-001119
*/
inline std::vector<Linear>
single_relation(unsigned n, unsigned k, const Linear& e, int d,
                Relation_Symbol rel) {
  std::vector<bool> changed(n);
  changed[k] = true;
  auto result = frame(n, changed);
  result.push_back(variable_relation(n, k, e, d, rel));
  return result;
}

/* @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
inline std::vector<Linear>
bounded_relation(unsigned n, unsigned k, const Linear& low,
                 const Linear& high, int d) {
  auto result = single_relation(n, k, low, d, GREATER_OR_EQUAL);
  result.push_back(variable_relation(n, k, high, d, LESS_OR_EQUAL));
  return result;
}

/* @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116 */
inline std::vector<Linear>
expression_relation(unsigned n, const Linear& lhs, Relation_Symbol rel,
                    const Linear& rhs) {
  std::vector<bool> changed(n);
  std::vector<int> a(2 * n);
  for (unsigned j = 0; j < n; ++j) {
    changed[j] = lhs.a[j] != 0;
    a[n + j] = lhs.a[j];
    a[j] = -rhs.a[j];
  }
  auto result = frame(n, changed);
  result.push_back(compare(a, lhs.b - rhs.b, rel));
  return result;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
inline std::vector<bool>
modified(unsigned n, unsigned operation, unsigned k, const Linear& lhs) {
  std::vector<bool> result(n);
  if (operation == 4 || operation == 5) {
    for (unsigned j = 0; j < n; ++j) {
      result[j] = lhs.a[j] != 0;
    }
  } else {
    result[k] = true;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001119
*/
inline Halfspaces
preserved(unsigned n, const std::vector<Linear>& entry,
          const std::vector<bool>& changed) {
  Halfspaces result = V::halfspaces(n, entry);
  for (unsigned j = 0; j < n; ++j) {
    if (changed[j]) {
      result = C::parallel_tighten(C::eliminate(result, j));
    }
  }
  return result;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
inline bool
preserves_difference_class(const Linear& e, int denominator) {
  unsigned count = 0;
  for (int a : e.a) {
    if (a != 0) {
      if (a != denominator) {
        return false;
      }
      ++count;
    }
  }
  return count <= 1;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
inline Linear_Expression
expression(const Linear& row) {
  Linear_Expression result(row.b);
  for (unsigned j = 0; j < row.a.size(); ++j) {
    if (row.a[j]) {
      result += row.a[j] * Variable(j);
    }
  }
  return result;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118
   @verifies PPL-SPEC-001119 */
inline bool
member(const Halfspaces& rows, const std::vector<mpq_class>& point) {
  for (const Halfspace& h : rows) {
    mpq_class value = 0;
    for (unsigned j = 0; j < h.a.size(); ++j) {
      value += h.a[j] * point[j];
    }
    if (value > h.b || (h.strict && value == h.b)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
inline std::vector<std::vector<Linear>>
inputs(unsigned n) {
  if (n == 0) {
    return {{}, {{{}, -1, 1}}};
  }
  std::vector<int> zero(n), x(n);
  x[0] = 1;
  std::vector<int> minus_x = x;
  minus_x[0] = -1;
  std::vector<std::vector<Linear>> result{
    {},           {{zero, -1, 1}}, {{x, 2, 1}, {minus_x, 3, 1}},
    {{x, -1, 0}}, {{x, 0, 1}},     {{minus_x, 0, 1}}};
  if (n > 1) {
    std::vector<int> y(n), minus_y(n), difference(n);
    y[1] = 1;
    minus_y[1] = -1;
    difference[0] = 1;
    difference[1] = -1;
    result.push_back(
      {{x, 0, 1}, {minus_x, 3, 1}, {y, 1, 1}, {minus_y, 2, 1}});
    result.push_back({{difference, -1, 0}, {x, 0, 1}, {minus_x, 3, 1}});
    result.push_back({{difference, -1, 1}, {y, 0, 1}});
    auto opposite = difference;
    for (int& a : opposite) {
      a = -a;
    }
    result.push_back({{difference, -1, 1}, {opposite, 0, 1}});
  }
  return result;
}

/* @verifies PPL-SPEC-001111
   @verifies PPL-SPEC-001112
   @verifies PPL-SPEC-001113
   @verifies PPL-SPEC-001114
   @verifies PPL-SPEC-001115
   @verifies PPL-SPEC-001116
   @verifies PPL-SPEC-001117
   @verifies PPL-SPEC-001118 */
inline std::vector<Linear>
expressions(unsigned n) {
  std::vector<Linear> result{{std::vector<int>(n), 0, 0},
                             {std::vector<int>(n), 1, 0}};
  for (unsigned j = 0; j < n; ++j) {
    for (int a : {-2, -1, 1, 2}) {
      std::vector<int> coefficients(n);
      coefficients[j] = a;
      result.push_back({coefficients, 1, 0});
      if (a == 1) {
        result.push_back({coefficients, 0, 0});
      }
    }
  }
  if (n > 1) {
    std::vector<int> a(n);
    a[0] = 1;
    a[1] = -2;
    result.push_back({a, -1, 0});
    a[1] = 1;
    result.push_back({a, 2, 0});
  }
  return result;
}
} // namespace BD_Shape_Affine_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_AFFINE_ORACLE_HH)
