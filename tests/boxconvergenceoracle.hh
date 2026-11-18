/* Independent threshold and complete-boundary models for Box convergence.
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

#ifndef PPL_TEST_BOX_CONVERGENCE_ORACLE_HH
#define PPL_TEST_BOX_CONVERGENCE_ORACLE_HH 1

#include "boxsetoracle.hh"
#include <sstream>

namespace Box_Convergence_Oracle {

using namespace Box_Set_Oracle;

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline bool
subset(const Product& a, const Product& b) {
  return empty(a) || (!empty(b) && same(intersect(a, b), a));
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
*/
inline Product
widening(const Product& current, const Product& previous,
         const std::vector<mpq_class>& thresholds) {
  if (empty(previous)) {
    return current;
  }
  Product result = current;
  for (std::size_t i = 0; i < result.axes.size(); ++i) {
    Axis& r = result.axes[i];
    const Axis& p = previous.axes[i];
    if (!r.lower_infinite && p.lower > r.lower) {
      bool found = false;
      mpq_class selected;
      for (const auto& t : thresholds) {
        if (t <= r.lower && (!found || selected < t)) {
          selected = t;
          found = true;
        }
      }
      if (found) {
        r.lower = selected;
      } else {
        r.lower_infinite = true;
      }
    }
    if (!r.upper_infinite && p.upper < r.upper) {
      bool found = false;
      mpq_class selected;
      for (const auto& t : thresholds) {
        if (r.upper <= t && (!found || t < selected)) {
          selected = t;
          found = true;
        }
      }
      if (found) {
        r.upper = selected;
      } else {
        r.upper_infinite = true;
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001035
*/
inline const std::vector<mpq_class>&
defaults() {
  static const std::vector<mpq_class> values = {-2, -1, 0, 1, 2};
  return values;
}

/*!
  @verifies PPL-SPEC-001035
*/
inline Product
delayed(const Product& current, const Product& previous, unsigned& tokens) {
  const Product next = widening(current, previous, defaults());
  if (tokens == 0) {
    return next;
  }
  if (!same(next, current)) {
    --tokens;
  }
  return current;
}

/*!
  @verifies PPL-SPEC-001037
*/
inline Product
narrowing(const Product& current, const Product& previous) {
  if (empty(current)) {
    return current;
  }
  Product result = current;
  for (std::size_t i = 0; i < result.axes.size(); ++i) {
    Axis& r = result.axes[i];
    const Axis& p = previous.axes[i];
    if (!p.lower_infinite) {
      r.lower_infinite = false;
      r.lower = p.lower;
      r.lower_open = p.lower_open;
    }
    if (!p.upper_infinite) {
      r.upper_infinite = false;
      r.upper = p.upper;
      r.upper_open = p.upper_open;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001036
*/
struct Row {
  std::vector<int> a;
  int b;
  bool equality;
};

/*!
  @verifies PPL-SPEC-001036
*/
inline Constraint_System
constraints(unsigned dimension, const std::vector<Row>& rows) {
  Constraint_System result;
  result.set_space_dimension(dimension);
  for (const auto& row : rows) {
    Linear_Expression expression(row.b);
    for (unsigned i = 0; i < row.a.size(); ++i) {
      if (row.a[i]) {
        expression += row.a[i] * Variable(i);
      }
    }
    result.insert(row.equality ? expression == 0 : expression >= 0);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001036
*/
inline Product
limiting(const Product& entry, const std::vector<Row>& rows) {
  Product result{std::vector<Axis>(entry.axes.size()), false};
  for (const auto& row : rows) {
    unsigned count = 0, coordinate = 0;
    for (unsigned i = 0; i < row.a.size(); ++i) {
      if (row.a[i]) {
        ++count;
        coordinate = i;
      }
    }
    if (count != 1) {
      continue;
    }
    const Axis range = affine_range(entry, row.a, row.b);
    const bool all = row.equality
                       ? !range.lower_infinite && !range.upper_infinite &&
                           range.lower == 0 && range.upper == 0
                       : !range.lower_infinite && range.lower >= 0;
    if (!all) {
      continue;
    }
    const mpq_class boundary = -mpq_class(row.b) / row.a[coordinate];
    Axis selected;
    if (row.equality || row.a[coordinate] > 0) {
      selected.lower_infinite = false;
      selected.lower = boundary;
      selected.lower_open = false;
    }
    if (row.equality || row.a[coordinate] < 0) {
      selected.upper_infinite = false;
      selected.upper = boundary;
      selected.upper_open = false;
    }
    result.axes[coordinate] = intersect(result.axes[coordinate], selected);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001036
*/
inline Product
limited(const Product& current, const Product& previous,
        const std::vector<Row>& rows, unsigned& tokens) {
  if (empty(current) || empty(previous) || current.axes.empty()) {
    return current;
  }
  return intersect(delayed(current, previous, tokens),
                   limiting(current, rows));
}

/*!
  @verifies PPL-SPEC-001036
*/
inline std::vector<Row>
limits(unsigned n) {
  std::vector<Row> result;
  for (unsigned j = 0; j < n; ++j) {
    for (int b : {-3, -1, 0, 1, 3}) {
      for (int a : {-2, -1, 1, 2}) {
        Row row{std::vector<int>(n), b, false};
        row.a[j] = a;
        result.push_back(row);
      }
    }
    Row equation{std::vector<int>(n), 0, true};
    equation.a[j] = 2;
    result.push_back(equation);
  }
  result.push_back({std::vector<int>(n), 1, false});
  result.push_back({std::vector<int>(n), -1, false});
  if (n > 1) {
    Row relational{std::vector<int>(n), -1, false};
    relational.a[0] = 1;
    relational.a[n - 1] = -2;
    result.push_back(relational);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001036
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}
} // namespace Box_Convergence_Oracle
#endif // !defined(PPL_TEST_BOX_CONVERGENCE_ORACLE_HH)
