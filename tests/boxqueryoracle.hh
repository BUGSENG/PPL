/* Exact objective projection and generator membership models for box queries.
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

#ifndef PPL_TEST_BOX_QUERY_ORACLE_HH
#define PPL_TEST_BOX_QUERY_ORACLE_HH 1

#include "checked_test_conversions.hh"
#include "boxrefinementoracle.hh"
#include <cmath>
#include <limits>

namespace Box_Query_Oracle {

using namespace Box_Refinement_Oracle;

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
struct Range {
  Axis values;
  bool empty;
};

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param input Source value or stream supplying the controlled record.
  \param objective Affine objective whose exact range is modeled.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline Range
objective_range(const Product& input, const Linear& objective) {
  const std::size_t n = input.axes.size();
  if (empty(input)) {
    return {Axis{}, true};
  }
  std::vector<Halfspace> hs;
  for (std::size_t i = 0; i < n; ++i) {
    const Axis& a = input.axes[i];
    if (!a.lower_infinite) {
      Halfspace h{std::vector<mpq_class>(n + 1), -a.lower, a.lower_open};
      h.a[i] = -1;
      hs.push_back(h);
    }
    if (!a.upper_infinite) {
      Halfspace h{std::vector<mpq_class>(n + 1), a.upper, a.upper_open};
      h.a[i] = 1;
      hs.push_back(h);
    }
  }
  // Add t = a.x+b, then project away every original coordinate.
  Halfspace h{std::vector<mpq_class>(n + 1), mpq_class(objective.b), false};
  for (std::size_t i = 0; i < objective.a.size(); ++i) {
    h.a[i] = -objective.a[i];
  }
  h.a[n] = 1;
  hs.push_back(h);
  for (mpq_class& a : h.a) {
    a = -a;
  }
  h.b = -h.b;
  hs.push_back(h);
  for (std::size_t i = 0; i < n; ++i) {
    hs = eliminate(hs, i);
  }
  Axis range;
  for (const Halfspace& bound : hs) {
    if (impossible(bound)) {
      return {Axis{}, true};
    }
    if (bound.a[n] == 0) {
      continue;
    }
    const mpq_class value = bound.b / bound.a[n];
    Axis limit;
    if (bound.a[n] > 0) {
      limit.upper_infinite = false;
      limit.upper = value;
      limit.upper_open = bound.strict;
    } else {
      limit.lower_infinite = false;
      limit.lower = value;
      limit.lower_open = bound.strict;
    }
    range = intersect(range, limit);
  }
  return {range, empty(range)};
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param x First source entry value in the independent comparison.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline mpq_class
coefficient_value(Coefficient_traits::const_reference x) {
  mpq_class value;
  assign_r(value, x, ROUND_NOT_NEEDED);
  return value;
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param g Generator or second reference object used by this control.
  \param n Independent integer input or reference-case size.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline std::vector<mpq_class>
coordinates(const Generator& g, unsigned n) {
  std::vector<mpq_class> point(n);
  const mpq_class divisor = coefficient_value(g.divisor());
  for (unsigned i = 0; i < n && i < g.space_dimension(); ++i) {
    point[i] = coefficient_value(g.coefficient(Variable(i))) / divisor;
  }
  return point;
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param n Independent integer input or reference-case size.
  \param d Denominator or exponent selected for this exact reference value.
  \param value Input value inspected or supplied by this control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline bool
canonical_fraction(const Coefficient& n, const Coefficient& d,
                   const mpq_class& value) {
  const mpq_class numerator = coefficient_value(n),
                  denominator = coefficient_value(d);
  return denominator > 0 && numerator == value.get_num() &&
         denominator == value.get_den();
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param g Generator or second reference object used by this control.
  \param input Source value or stream supplying the controlled record.
  \param e Expression, element or boundary descriptor used by this control.
  \param extremum Exact lower or upper extremal value selected by the model.
  \param attained Whether the reference extremum belongs to the represented
    set.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline bool
witness(const Generator& g, const Product& input, const Linear& e,
        const mpq_class& extremum, bool attained) {
  if (g.space_dimension() > input.axes.size() || g.divisor() <= 0 ||
      (attained ? !g.is_point() : !g.is_closure_point())) {
    return false;
  }
  Product admitted = input;
  if (!attained) {
    for (Axis& a : admitted.axes) {
      a.lower_open = false;
      a.upper_open = false;
    }
  }
  const std::vector<mpq_class> point = coordinates(g, PPL_Test::checked_integer_cast<unsigned>(input.axes.size()));
  return member(admitted, point) && evaluate(e, point) == extremum;
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \tparam F Scalar or control type selected for this verification family.
  \param x First source entry value in the independent comparison.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
template <typename F>
mpq_class
binary_value(F x) {
  if (x == 0) {
    return 0;
  }
  const bool negative = x < 0;
  int exponent;
  F fraction = std::frexp(negative ? -x : x, &exponent);
  mpz_class bits = 0;
  for (int i = 0; i < std::numeric_limits<F>::digits; ++i) {
    bits <<= 1;
    fraction = std::ldexp(fraction, 1);
    if (fraction >= 1) {
      ++bits;
      fraction -= 1;
    }
  }
  mpq_class result(negative ? -bits : bits);
  const int shift = exponent - std::numeric_limits<F>::digits;
  if (shift >= 0) {
    result.get_num() <<= shift;
  } else {
    result.get_den() <<= -shift;
  }
  result.canonicalize();
  return result;
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline std::vector<Product>
query_models(unsigned n) {
  std::vector<Product> result = models(n);
  if (n) {
    for (const Axis& special : std::vector<Axis>{
           bounded(q(1, 2), q(1, 2)), bounded(-2, -1, false, true),
           bounded(1, 2, true, true), bounded(1, 2, true, false),
           bounded(1, 2, false, true), ray(1, true, true),
           ray(1, true, false), ray(-1, false, true),
           ray(-1, false, false)}) {
      Product p{std::vector<Axis>(n, bounded(-1, 1)), false};
      p.axes[n - 1] = special;
      result.push_back(p);
    }
    Product fixed{std::vector<Axis>(n), false};
    const mpq_class values[] = {q(1, 2), q(-1, 3), q(2, 3)};
    for (unsigned i = 0; i < n; ++i) {
      fixed.axes[i] = bounded(values[i % 3], values[i % 3]);
    }
    result.push_back(fixed);
  }
  return result;
}

/*!
  \brief Compute exact affine query values and witnesses from literal box
    endpoints.
  \param n Independent integer input or reference-case size.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001032
  @verifies PPL-SPEC-001033
*/
inline std::vector<Linear>
objectives(unsigned n) {
  std::vector<Linear> result;
  unsigned count = 1;
  for (unsigned i = 0; i < n; ++i) {
    count *= 3;
  }
  for (unsigned key = 0; key < count; ++key) {
    for (int constant : {-1, 0, 2}) {
      Linear e{std::vector<int>(n), constant, 0};
      unsigned digits = key;
      for (unsigned i = 0; i < n; ++i, digits /= 3) {
        e.a[i] = int(digits % 3) - 1;
      }
      result.push_back(e);
    }
  }
  return result;
}
} // namespace Box_Query_Oracle
#endif // !defined(PPL_TEST_BOX_QUERY_ORACLE_HH)
