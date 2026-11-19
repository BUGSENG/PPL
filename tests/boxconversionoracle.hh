/* Independent coordinate models for numerical-domain conversion.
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

#ifndef PPL_TEST_BOX_CONVERSION_ORACLE_HH
#define PPL_TEST_BOX_CONVERSION_ORACLE_HH 1

#include "boxrefinementoracle.hh"

namespace Box_Conversion_Oracle {

using namespace Box_Refinement_Oracle;

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Product
universe(unsigned n) {
  return {std::vector<Axis>(n), false};
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \param rows Literal rows defining the independent matrix or system.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Constraint_System
constraints(unsigned n, const std::vector<Linear>& rows) {
  Constraint_System result;
  result.set_space_dimension(n);
  for (const Linear& row : rows) {
    result.insert(constraint(row));
  }
  return result;
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \param rows Literal rows defining the independent matrix or system.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Product
projection(unsigned n, const std::vector<Linear>& rows) {
  return exact_hull(universe(n), rows);
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param p Reference point, product or borrowed storage address.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Product
closed(Product p) {
  for (Axis& a : p.axes) {
    a.lower_open = false;
    a.upper_open = false;
  }
  return p;
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \param value Input value inspected or supplied by this control.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
template <typename I>
bool
matches(const Box<I>& value, const Product& expected) {
  return value.OK() && same(observe(value), expected);
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \tparam I Interval or geometric-domain type selected for the reference
    comparison.
  \param value Input value inspected or supplied by this control.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
template <typename I>
bool
encloses(const Box<I>& value, const Product& expected) {
  return value.OK() && subset(expected, observe(value));
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
enum Kind {
  POINT,
  CLOSURE,
  RAY,
  LINE
};

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
struct Vector {
  Kind kind;
  std::vector<int> coordinates;
  unsigned denominator = 1;
};

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param v Literal coefficient vector or reference value.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Linear_Expression
vector_expression(const Vector& v) {
  return expression({v.coordinates, 0, 0});
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \param vectors Collection of exact reference coefficient vectors.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Generator_System
generators(unsigned n, const std::vector<Vector>& vectors) {
  Generator_System result;
  result.set_space_dimension(n);
  for (const Vector& v : vectors) {
    const Linear_Expression e = vector_expression(v);
    result.insert(v.kind == POINT     ? point(e, v.denominator)
                  : v.kind == CLOSURE ? closure_point(e, v.denominator)
                  : v.kind == RAY     ? ray(e)
                                      : line(e));
  }
  return result;
}

/*!
  \brief Coordinate extrema of finite convex combinations, then direction
    extension.
  \param n Independent integer input or reference-case size.
  \param vectors Collection of exact reference coefficient vectors.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Product
generator_hull(unsigned n, const std::vector<Vector>& vectors) {
  Product result = universe(n);
  result.forced_empty = vectors.empty();
  for (unsigned i = 0; i < n && !result.forced_empty; ++i) {
    bool first = true;
    for (const Vector& v : vectors) {
      if (v.kind == POINT || v.kind == CLOSURE) {
        const mpq_class x = q(v.coordinates[i], v.denominator);
        const bool open = v.kind == CLOSURE;
        Axis& a = result.axes[i];
        if (first) {
          a = bounded(x, x, open, open);
          first = false;
        } else {
          if (x < a.lower) {
            a.lower = x;
            a.lower_open = open;
          } else if (x == a.lower) {
            a.lower_open = a.lower_open && open;
          }
          if (x > a.upper) {
            a.upper = x;
            a.upper_open = open;
          } else if (x == a.upper) {
            a.upper_open = a.upper_open && open;
          }
        }
      }
    }
    for (const Vector& v : vectors) {
      if (v.kind == LINE || v.kind == RAY) {
        Axis& a = result.axes[i];
        const int direction = v.coordinates[i];
        if (direction != 0 && (v.kind == LINE || direction < 0)) {
          a.lower_infinite = true;
          a.lower_open = true;
        }
        if (direction != 0 && (v.kind == LINE || direction > 0)) {
          a.upper_infinite = true;
          a.upper_open = true;
        }
      }
    }
  }
  return result;
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \param vectors Collection of exact reference coefficient vectors.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Grid
grid(unsigned n, const std::vector<Vector>& vectors) {
  Grid_Generator_System result(n);
  for (const Vector& v : vectors) {
    const Linear_Expression e = vector_expression(v);
    result.insert(v.kind == POINT  ? grid_point(e, v.denominator)
                  : v.kind == LINE ? grid_line(e)
                                   : parameter(e, v.denominator));
  }
  return Grid(result);
}

/*!
  \brief An affine lattice projection is fixed iff every base-point
    difference and every real/integer direction has zero component in that
    coordinate.
  \param n Independent integer input or reference-case size.
  \param vectors Collection of exact reference coefficient vectors.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline Product
lattice_hull(unsigned n, const std::vector<Vector>& vectors) {
  Product result = universe(n);
  result.forced_empty = vectors.empty();
  for (unsigned i = 0; i < n && !result.forced_empty; ++i) {
    mpq_class base = 0;
    bool first = true, variable = false;
    for (const Vector& v : vectors) {
      if (v.kind == POINT) {
        const mpq_class x = q(v.coordinates[i], v.denominator);
        if (first) {
          base = x;
          first = false;
        } else {
          variable = variable || x != base;
        }
      } else {
        variable = variable || v.coordinates[i] != 0;
      }
    }
    if (!variable) {
      result.axes[i] = bounded(base, base);
    }
  }
  return result;
}

/*!
  \brief Compute independent exact coordinate hulls for box conversion
    controls.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001046
  @verifies PPL-SPEC-001047
  @verifies PPL-SPEC-001048
  @verifies PPL-SPEC-001049
  @verifies PPL-SPEC-001050
*/
inline std::vector<std::vector<Linear>>
unary_rows(unsigned n) {
  std::vector<std::vector<Linear>> result{{}};
  if (!n) {
    result.push_back({{{}, 0, 0}});
    result.push_back({{{}, -1, 1}});
    return result;
  }
  std::vector<int> x(n);
  x[0] = 1;
  std::vector<int> minus_x = x;
  minus_x[0] = -1;
  result.push_back({{x, 2, 1}, {minus_x, 3, 1}});
  result.push_back({{x, 2, 2}, {minus_x, 3, 2}});
  result.push_back({{x, -2, 1}, {minus_x, 1, 1}});
  x[0] = 3;
  result.push_back({{x, -1, 0}});
  x[0] = -2;
  result.push_back({{x, 1, 0}});
  if (n > 1) {
    std::vector<int> y(n);
    y[n - 1] = -3;
    result.push_back({{x, 1, 1}, {y, 2, 2}});
  }
  result.push_back({{std::vector<int>(n), 0, 0}});
  result.push_back({{std::vector<int>(n), -1, 1}});
  return result;
}
} // namespace Box_Conversion_Oracle
#endif // !defined(PPL_TEST_BOX_CONVERSION_ORACLE_HH)
