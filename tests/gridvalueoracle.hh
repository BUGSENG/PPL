/* gridvalueoracle checks for rational-grid values.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifndef PPL_gridvalueoracle_hh
#define PPL_gridvalueoracle_hh 1

#include <algorithm>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace Grid_Value_Oracle {

using namespace Parma_Polyhedra_Library;
/*!
  @verifies PPL-SPEC-001305
*/
using Q = mpq_class;
/*!
  \brief Independent rational-grid model used by the test oracle.
  @verifies PPL-SPEC-001241
*/
using Vector = std::vector<Q>;

/*!
  @verifies PPL-SPEC-001305
*/
inline Q
fraction(int n, int d) {
  Q v(n, d);
  v.canonicalize();
  return v;
}

/*!
  \brief Independent rational-grid model used by the test oracle.
  @verifies PPL-SPEC-001241
*/
struct Row {
  std::vector<int> a;
  int b, modulus;
};

/*!
  \brief Independent rational-grid model used by the test oracle.
  @verifies PPL-SPEC-001241
*/
struct Direction {
  char kind;
  std::vector<int> a;
  int divisor;
};

/*!
  \brief Independent rational-grid model used by the test oracle.
  @verifies PPL-SPEC-001241
*/
struct Model {
  unsigned n;
  std::vector<Row> rows;
  std::vector<Direction> generators;
  bool empty, universe, discrete, integer_point;
};

/*!
  \brief Builds/evaluates the independent rational affine and congruence
    model, with integer parameters and real line directions.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline std::vector<Model>
models() {
  return {
    {0, {{{}, 0, 0}, {{}, 3, 3}}, {{'P', {}, 1}}, false, true, true, true},
    {0, {{{}, 1, 0}}, {}, true, false, true, false},
    {2,
     {},
     {{'P', {0, 0}, 1}, {'L', {1, 0}, 1}, {'L', {0, 1}, 1}},
     false,
     true,
     false,
     true},
    {2, {{{0, 0}, 1, 0}}, {}, true, false, true, false},
    {2,
     {{{2, 0}, 1, 0}, {{0, 2}, 3, 0}},
     {{'P', {1, 3}, 2}},
     false,
     false,
     true,
     false},
    {2,
     {{{1, 0}, 2, 0}, {{0, 1}, -1, 0}},
     {{'P', {2, -1}, 1}},
     false,
     false,
     true,
     true},
    {1,
     {{{1}, 2, 3}},
     {{'P', {2}, 1}, {'Q', {3}, 1}},
     false,
     false,
     true,
     true},
    {2,
     {{{2, 0}, 1, 4}},
     {{'P', {1, 0}, 2}, {'Q', {2, 0}, 1}, {'L', {0, 1}, 1}},
     false,
     false,
     false,
     false},
    {2,
     {{{2, -2}, 1, 0}},
     {{'P', {1, 0}, 2}, {'L', {1, 1}, 1}},
     false,
     false,
     false,
     false},
    {2,
     {{{1, 0}, 1, 2}, {{0, 1}, 2, 3}},
     {{'P', {1, 2}, 1}, {'Q', {2, 0}, 1}, {'Q', {0, 3}, 1}},
     false,
     false,
     true,
     true},
    {2,
     {{{1, -1}, 0, 0}, {{2, 0}, 1, 2}},
     {{'P', {1, 1}, 2}, {'Q', {1, 1}, 1}},
     false,
     false,
     true,
     false},
    {2,
     {},
     {{'P', {0, 0}, 1},
      {'L', {1, 1}, 1},
      {'L', {1, -1}, 1},
      {'P', {2, 0}, 2}},
     false,
     true,
     false,
     true},
    {1,
     {{{2}, 1, 1}},
     {{'P', {1}, 2}, {'P', {2}, 2}, {'Q', {2}, 2}},
     false,
     false,
     true,
     true},
    {1, {{{1}, 0, 2}, {{1}, 1, 2}}, {}, true, false, true, false},
    {3,
     {{{1, -1, 0}, 0, 0}, {{2, 0, 0}, 0, 1}},
     {{'P', {0, 0, 0}, 1}, {'Q', {1, 1, 0}, 2}, {'L', {0, 0, 1}, 1}},
     false,
     false,
     false,
     true},
    {1, {{{0}, 1, 2}}, {}, true, false, true, false},
    {2,
     {{{0, 0}, 0, 0}, {{0, 0}, 34, 17}},
     {{'P', {0, 0}, 1}, {'L', {1, 0}, 1}, {'L', {0, 1}, 1}},
     false,
     true,
     false,
     true},
    {1,
     {{{1}, 0, 1}},
     {{'P', {0}, 1}, {'P', {1}, 1}},
     false,
     false,
     true,
     true},
    {1,
     {{{2}, 1, 0}},
     {{'P', {1}, 2}, {'P', {2}, 4}},
     false,
     false,
     true,
     false}};
}

/*!
  \brief Builds/evaluates the independent rational affine and congruence
    model, with integer parameters and real line directions.
  \param a First exact reference factor, coordinate or vector.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline Linear_Expression
expression(const std::vector<int>& a) {
  Linear_Expression result;
  result.set_space_dimension(a.size());
  for (unsigned i = 0; i < a.size(); ++i) {
    result += a[i] * Variable(i);
  }
  return result;
}

/*!
  \brief Constructs the exact congruence representation of each independent
    grid model.
  \param m Independent rational-grid model.
  \return Exact congruence description of the independent reference model.
  @verifies PPL-SPEC-001245
*/
inline Congruence_System
congruences(const Model& m) {
  Congruence_System result;
  result.set_space_dimension(m.n);
  for (const auto& row : m.rows) {
    result.insert((expression(row.a) %= row.b) / row.modulus);
  }
  return result;
}

/*!
  \brief Constructs point/parameter/line descriptions independently of the
    grid constructor under test.
  \param m Independent rational-grid model.
  \param order Permutation of the independent generator description.
  \return Independent point/parameter/line description of the reference grid.
  @verifies PPL-SPEC-001246
*/
inline Grid_Generator_System
generators(const Model& m, const std::vector<unsigned>& order) {
  if (m.empty) {
    const Grid empty_grid(m.n, EMPTY);
    return empty_grid.grid_generators();
  }
  Grid_Generator_System result;
  for (unsigned i : order) {
    const auto& g = m.generators[i];
    const auto e = expression(g.a);
    if (g.kind == 'P') {
      result.insert(grid_point(e, g.divisor));
    } else if (g.kind == 'Q') {
      result.insert(parameter(e, g.divisor));
    } else {
      result.insert(grid_line(e));
    }
  }
  return result;
}

/*!
  \brief Constructs point/parameter/line descriptions independently of the
    grid constructor under test.
  \param m Independent rational-grid model.
  \return Independent point/parameter/line description of the reference grid.
  @verifies PPL-SPEC-001246
*/
inline Grid_Generator_System
generators(const Model& m) {
  std::vector<unsigned> order(m.generators.size());
  std::iota(order.begin(), order.end(), 0);
  return generators(m, order);
}

/*!
  @verifies PPL-SPEC-001305
*/
inline Q
rational(const Coefficient& value) {
  Q result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  \brief Builds/evaluates the independent rational affine and congruence
    model, with integer parameters and real line directions.
  \param a First exact reference factor, coordinate or vector.
  \param p Reference point used while enumerating model membership.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline Q
dot(const std::vector<int>& a, const Vector& p) {
  Q result = 0;
  for (unsigned i = 0; i < a.size(); ++i) {
    result += a[i] * p[i];
  }
  return result;
}

/*!
  \brief Evaluate exact congruence membership in the independent model.
  \param m Independent rational-grid model.
  \param p Reference point used while enumerating model membership.
  \return Whether the point satisfies the independent congruence conditions.
  @verifies PPL-SPEC-001241
*/
inline bool
satisfies(const Model& m, const Vector& p) {
  for (const auto& row : m.rows) {
    Q v = dot(row.a, p) - row.b;
    if (row.modulus == 0) {
      if (v != 0) {
        return false;
      }
    } else {
      v /= row.modulus;
      v.canonicalize();
      if (v.get_den() != 1) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Evaluate exact congruence membership in the independent model.
  \param system Independent constraint or congruence description.
  \param p Reference point used while enumerating model membership.
  \return Whether the point satisfies the independent congruence conditions.
  @verifies PPL-SPEC-001241
*/
inline bool
satisfies(const Congruence_System& system, const Vector& p) {
  for (const auto& row : system) {
    Q v = rational(row.inhomogeneous_term());
    for (unsigned i = 0; i < p.size(); ++i) {
      v += rational(row.coefficient(Variable(i))) * p[i];
    }
    const Q modulus = rational(row.modulus());
    if (modulus == 0) {
      if (v != 0) {
        return false;
      }
    } else {
      v /= modulus;
      v.canonicalize();
      if (v.get_den() != 1) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compute rational row rank without using the Grid implementation.
  \param rows Independent input rows or expected row description.
  \param n Literal value or size used to construct this test input.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline unsigned
rank(std::vector<Vector> rows, unsigned n) {
  unsigned pivot = 0;
  for (unsigned c = 0; c < n && pivot < rows.size(); ++c) {
    unsigned p = pivot;
    while (p < rows.size() && rows[p][c] == 0) {
      ++p;
    }
    if (p == rows.size()) {
      continue;
    }
    std::swap(rows[pivot], rows[p]);
    Q divisor = rows[pivot][c];
    for (unsigned j = c; j < n; ++j) {
      rows[pivot][j] /= divisor;
    }
    for (unsigned i = pivot + 1; i < rows.size(); ++i) {
      Q factor = rows[i][c];
      for (unsigned j = c; j < n; ++j) {
        rows[i][j] -= factor * rows[pivot][j];
      }
    }
    ++pivot;
  }
  return pivot;
}

/*!
  \brief Builds/evaluates the independent rational affine and congruence
    model, with integer parameters and real line directions.
  \param m Independent rational-grid model.
  \param lines_only Restrict the reference directions to continuous line
    directions.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-001241
*/
inline std::vector<Vector>
directions(const Model& m, bool lines_only = false) {
  std::vector<Vector> result;
  Vector origin;
  for (const auto& g : m.generators) {
    if (g.kind == 'P') {
      for (int a : g.a) {
        origin.push_back(fraction(a, g.divisor));
      }
      break;
    }
  }
  for (const auto& g : m.generators) {
    if (lines_only && g.kind != 'L') {
      continue;
    }
    Vector v;
    for (unsigned i = 0; i < m.n; ++i) {
      v.push_back(fraction(g.a[i], g.divisor) -
                  (g.kind == 'P' ? origin[i] : Q(0)));
    }
    result.push_back(v);
  }
  return result;
}

/*!
  \brief Compare bounded sample membership between the model and exported
    congruences.
  \param observed Value observed after the operation under test.
  \param m Independent rational-grid model.
  \param p Reference point used while enumerating model membership.
  \param coordinate Coordinate retained by the projection input.
  \return Whether every sampled point has matching model and congruence
    membership.
  @verifies PPL-SPEC-001241
*/
inline bool
membership(const Congruence_System& observed, const Model& m, Vector& p,
           unsigned coordinate) {
  if (coordinate == m.n) {
    return satisfies(observed, p) == satisfies(m, p);
  }
  for (int denominator : {1, 2, 3}) {
    for (int numerator = -4; numerator <= 4; ++numerator) {
      p[coordinate] = fraction(numerator, denominator);
      if (!membership(observed, m, p, coordinate + 1)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compares borrowed congruence/generator views with the independent
    mathematical grid model.
  \param value Value supplied to this contract check.
  \param m Independent rational-grid model.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001250
*/
inline bool
views(const Grid& value, const Model& m) {
  if (value.space_dimension() != m.n) {
    return false;
  }
  for (unsigned view = 0; view < 4; ++view) {
    Congruence_System observed;
    if (view < 2) {
      observed =
        view == 0 ? value.congruences() : value.minimized_congruences();
    } else {
      const Grid_Generator_System independent =
        view == 2 ? value.grid_generators()
                  : value.minimized_grid_generators();
      if (independent.space_dimension() != m.n) {
        return false;
      }
      const Grid reconstructed(independent);
      observed = reconstructed.congruences();
    }
    Vector p(m.n);
    if (observed.space_dimension() != m.n || !membership(observed, m, p, 0)) {
      return false;
    }
  }
  return value.OK();
}

/*!
  \brief Checks dimensions, empty/universe/singleton/discrete classifications
    against the independent model.
  \param value Value supplied to this contract check.
  \param m Independent rational-grid model.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001248
  @verifies PPL-SPEC-001249
*/
inline bool
classify(const Grid& value, const Model& m) {
  // Query discreteness before any operation that could normalize the rows.
  if (value.is_discrete() != m.discrete) {
    return false;
  }
  const unsigned affine = m.empty ? 0 : rank(directions(m), m.n);
  if (value.space_dimension() != m.n || value.affine_dimension() != affine ||
      value.is_empty() != m.empty || value.is_universe() != m.universe ||
      value.is_bounded() != (m.empty || affine == 0) ||
      !value.is_topologically_closed() ||
      value.contains_integer_point() != m.integer_point) {
    return false;
  }
  const auto lines = directions(m, true);
  const auto line_rank = rank(lines, m.n);
  for (unsigned i = 0; i < m.n; ++i) {
    auto with_axis = lines;
    Vector axis(m.n);
    axis[i] = 1;
    with_axis.push_back(axis);
    const bool constrained = m.empty || rank(with_axis, m.n) != line_rank;
    if (value.constrains(Variable(i)) != constrained) {
      return false;
    }
  }
  try {
    (void)value.constrains(Variable(m.n));
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.OK();
}

/*!
  \brief Captures the grid representation before/after single-generator
    insertion checks so unintended state changes can be detected.
  \tparam T Scalar or element type selected for this control.
  \param value Value supplied to this contract check.
  \return Captured representation used to compare unchanged state or output.
  @verifies PPL-SPEC-001273
*/
template <class T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}
} // namespace Grid_Value_Oracle
#endif // !defined(PPL_gridvalueoracle_hh)
