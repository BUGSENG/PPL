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

#ifndef PPL_TEST_BD_SHAPE_VALUE_ORACLE_HH
#define PPL_TEST_BD_SHAPE_VALUE_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "boxrefinementoracle.hh"
#include "boxsetoracle.hh"
#include <limits>

namespace BD_Shape_Value_Oracle {

using namespace Box_Refinement_Oracle;

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
struct Range {
  bool empty = false;
  Axis axis;
};

/* @verifies PPL-SPEC-001064
   @verifies PPL-SPEC-001065
   @verifies PPL-SPEC-001068
   @verifies PPL-SPEC-001069
   @verifies PPL-SPEC-001070
   @verifies PPL-SPEC-001071 */
inline Constraint_System
constraints(unsigned n, const std::vector<Linear>& rows) {
  Constraint_System cs;
  cs.set_space_dimension(n);
  for (const Linear& row : rows) {
    cs.insert(constraint(row));
  }
  return cs;
}

/*!
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline std::vector<Halfspace>
halfspaces(unsigned n, const std::vector<Linear>& rows) {
  std::vector<Halfspace> hs;
  for (const Linear& row : rows) {
    Halfspace h{std::vector<mpq_class>(n), mpq_class(row.b),
                row.relation == 2};
    for (unsigned i = 0; i < row.a.size(); ++i) {
      h.a[i] = -row.a[i];
    }
    hs.push_back(h);
    if (row.relation == 0) {
      for (auto& c : h.a) {
        c = -c;
      }
      h.b = -h.b;
      hs.push_back(h);
    }
  }
  return hs;
}

/*!
  @verifies PPL-SPEC-001056
*/
inline Range
range(unsigned n, const std::vector<Linear>& rows, const Linear& objective) {
  std::vector<Halfspace> hs = halfspaces(n + 1, rows);
  Halfspace graph{std::vector<mpq_class>(n + 1), mpq_class(objective.b),
                  false};
  for (unsigned i = 0; i < objective.a.size(); ++i) {
    graph.a[i] = -objective.a[i];
  }
  graph.a[n] = 1;
  hs.push_back(graph);
  for (auto& a : graph.a) {
    a = -a;
  }
  graph.b = -graph.b;
  hs.push_back(graph);
  for (unsigned i = 0; i < n; ++i) {
    hs = eliminate(hs, i);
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
  result.empty = empty(result.axis);
  return result;
}

/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001066
  @verifies PPL-SPEC-001119
*/
inline bool
feasible(unsigned n, const std::vector<Linear>& rows) {
  return !range(n, rows, {std::vector<int>(n), 0, 1}).empty;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001066
*/
inline bool
implies(unsigned n, const std::vector<Linear>& source, const Linear& row) {
  const Range r = range(n, source, row);
  if (r.empty) {
    return true;
  }
  if (row.relation == 0) {
    return !r.axis.lower_infinite && !r.axis.upper_infinite &&
           r.axis.lower == 0 && r.axis.upper == 0;
  }
  return !r.axis.lower_infinite &&
         (r.axis.lower > 0 ||
          (r.axis.lower == 0 && (row.relation == 1 || r.axis.lower_open)));
}

/*!
  @verifies PPL-SPEC-001066
*/
inline bool
subset(unsigned n, const std::vector<Linear>& source,
       const std::vector<Linear>& target) {
  for (const Linear& row : target) {
    if (!implies(n, source, row)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001066
*/
inline bool
same(unsigned n, const std::vector<Linear>& left,
     const std::vector<Linear>& right) {
  return subset(n, left, right) && subset(n, right, left);
}

/*!
  @verifies PPL-SPEC-001056
*/
inline bool
member(const std::vector<Linear>& rows, const std::vector<mpq_class>& point) {
  for (const Linear& row : rows) {
    const mpq_class value = evaluate(row, point);
    if (row.relation == 0   ? value != 0
        : row.relation == 1 ? value < 0
                            : value <= 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001065
*/
inline std::vector<Linear>
integral_abstraction(const std::vector<Linear>& rows,
                     bool integer_points = false) {
  std::vector<Linear> result;
  for (const Linear& row : rows) {
    unsigned scale = 0;
    for (int a : row.a) {
      if (a) {
        scale = std::abs(a);
        break;
      }
    }
    if (!scale) {
      result.push_back(row);
      continue;
    }
    for (unsigned sign = 0; sign < (row.relation == 0 ? 2U : 1U); ++sign) {
      Linear normalized{row.a, 0, 1};
      for (int& a : normalized.a) {
        a = (sign ? -a : a) / int(scale);
      }
      const mpq_class bound = q(sign ? -row.b : row.b, scale);
      mpz_class integer;
      if (integer_points) {
        mpz_fdiv_q(integer.get_mpz_t(), bound.get_num_mpz_t(),
                   bound.get_den_mpz_t());
      } else {
        mpz_cdiv_q(integer.get_mpz_t(), bound.get_num_mpz_t(),
                   bound.get_den_mpz_t());
      }
      normalized.b = PPL_Test::checked_int(integer);
      result.push_back(normalized);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
*/
inline unsigned
rank(std::vector<std::vector<mpq_class>> matrix, unsigned n) {
  unsigned result = 0;
  for (unsigned col = 0; col < n && result < matrix.size(); ++col) {
    unsigned pivot = result;
    while (pivot < matrix.size() && matrix[pivot][col] == 0) {
      ++pivot;
    }
    if (pivot == matrix.size()) {
      continue;
    }
    std::swap(matrix[pivot], matrix[result]);
    const mpq_class divisor = matrix[result][col];
    for (auto& x : matrix[result]) {
      x /= divisor;
    }
    for (unsigned i = 0; i < matrix.size(); ++i) {
      if (i != result) {
        const mpq_class factor = matrix[i][col];
        for (unsigned j = 0; j < n; ++j) {
          matrix[i][j] -= factor * matrix[result][j];
        }
      }
    }
    ++result;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001065
*/
inline unsigned
affine_dimension(unsigned n, const std::vector<Linear>& rows) {
  if (!feasible(n, rows)) {
    return 0;
  }
  std::vector<std::vector<mpq_class>> equalities;
  for (unsigned i = 0; i < n; ++i) {
    for (unsigned j = 0; j <= n; ++j) {
      if (j != i) {
        Linear normal{std::vector<int>(n), 0, 1};
        normal.a[i] = 1;
        if (j < n) {
          normal.a[j] = -1;
        }
        const Range r = range(n, rows, normal);
        if (!r.axis.lower_infinite && !r.axis.upper_infinite &&
            r.axis.lower == r.axis.upper) {
          equalities.emplace_back(normal.a.begin(), normal.a.end());
        }
      }
    }
  }
  return n - rank(equalities, n);
}

/*!
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001065
*/
inline bool
bounded(unsigned n, const std::vector<Linear>& rows) {
  if (!feasible(n, rows)) {
    return true;
  }
  for (unsigned i = 0; i < n; ++i) {
    Linear normal{std::vector<int>(n), 0, 1};
    normal.a[i] = 1;
    const Range r = range(n, rows, normal);
    if (r.axis.lower_infinite || r.axis.upper_infinite) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001065
*/
inline bool
constrains(unsigned n, const std::vector<Linear>& rows, unsigned variable) {
  if (!feasible(n, rows)) {
    return true;
  }
  for (const Linear& row : rows) {
    if (row.a[variable]) {
      return true;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
*/
inline Box_Set_Oracle::Product
scalar_product(const Range& range) {
  const Axis& a = range.axis;
  return {{{a.lower_infinite, a.upper_infinite, a.lower, a.upper,
            a.lower_open, a.upper_open}},
          range.empty};
}

/*!
  @verifies PPL-SPEC-001067
*/
inline Poly_Con_Relation
constraint_relation(unsigned n, const std::vector<Linear>& rows,
                    const Linear& descriptor) {
  return Box_Set_Oracle::constraint_relation(
    scalar_product(range(n, rows, descriptor)), {1}, 0, descriptor.relation);
}

/*!
  @verifies PPL-SPEC-001068
*/
inline Poly_Con_Relation
congruence_relation(unsigned n, const std::vector<Linear>& rows,
                    const Linear& descriptor, unsigned modulus) {
  return Box_Set_Oracle::congruence_relation(
    scalar_product(range(n, rows, descriptor)), {1}, 0, modulus);
}

/*!
  @verifies PPL-SPEC-001069
*/
inline bool
subsumes(unsigned n, const std::vector<Linear>& rows,
         const std::vector<int>& coordinates, unsigned divisor,
         unsigned kind) {
  if (!feasible(n, rows)) {
    return false;
  }
  std::vector<mpq_class> value(n);
  for (unsigned i = 0; i < coordinates.size(); ++i) {
    value[i] = q(coordinates[i], divisor);
  }
  if (kind < 2) {
    return member(rows, value);
  }
  for (const Linear& row : rows) {
    mpq_class derivative = 0;
    for (unsigned i = 0; i < row.a.size(); ++i) {
      derivative += row.a[i] * value[i];
    }
    if (kind == 3 || row.relation == 0) {
      if (derivative != 0) {
        return false;
      }
    } else if (derivative < 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001065
  @verifies PPL-SPEC-001066
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001069
*/
inline std::vector<std::vector<Linear>>
systems(unsigned n) {
  std::vector<std::vector<Linear>> result{{}, {{std::vector<int>(n), -1, 1}}};
  if (!n) {
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  auto negative = x;
  negative[0] = -1;
  result.push_back({{x, 2, 1}, {negative, 3, 1}});
  result.push_back({{x, 0, 0}});
  x[0] = 3;
  result.push_back({{x, -1, 0}});
  result.push_back({{x, -1, 1}, {negative, 0, 1}});
  if (n > 1) {
    std::vector<int> difference(n);
    difference[0] = 1;
    difference[1] = -1;
    std::vector<int> y(n);
    y[1] = 1;
    auto negative_y = y;
    negative_y[1] = -1;
    result.push_back({{difference, -1, 0}});
    result.push_back({{difference, 1, 1}, {y, 2, 1}, {negative, 3, 1}});
    result.push_back({{difference, 0, 0}, {x, -1, 0}});
    for (int& a : difference) {
      a = -a;
    }
    result.push_back({{difference, -2, 1}, {y, 1, 0}});
    if (n > 2) {
      std::vector<int> chain(n);
      chain[1] = 1;
      chain[2] = -1;
      result.push_back({{difference, 1, 0}, {chain, -2, 0}, {y, 0, 0}});
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
*/
inline std::vector<Linear>
objectives(unsigned n) {
  std::vector<Linear> result{{std::vector<int>(n), 0, 1},
                             {std::vector<int>(n), -2, 1}};
  for (unsigned i = 0; i < n; ++i) {
    for (int c : {-2, 1}) {
      Linear e{std::vector<int>(n), 1, 1};
      e.a[i] = c;
      result.push_back(e);
    }
  }
  if (n > 1) {
    Linear e{std::vector<int>(n), -1, 1};
    e.a[0] = 1;
    e.a[1] = -1;
    result.push_back(e);
    e.a[0] = 2;
    e.a[1] = 1;
    result.push_back(e);
  }
  return result;
}
} // namespace BD_Shape_Value_Oracle
#endif // !defined(PPL_TEST_BD_SHAPE_VALUE_ORACLE_HH)
