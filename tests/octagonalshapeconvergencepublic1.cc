/* Installed octagonal convergence interfaces.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_OCTAGONAL_CONVERGENCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <forward_list>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = Octagonal_Shape<mpq_class>;

Shape
interval(int lower, int upper) {
  const Variable x(0);
  Shape result(1);
  result.add_constraint(x >= lower);
  result.add_constraint(x <= upper);
  return result;
}

bool
endpoints(const Shape& value, int lower, int upper) {
  const Variable x(0);
  Coefficient n = 17, d = 19;
  bool attained = false;
  return value.minimize(x, n, d, attained) && attained && d > 0 &&
         n == lower * d && value.maximize(x, n, d, attained) && attained &&
         d > 0 && n == upper * d;
}

/*! @verifies PPL-SPEC-001214
    @verifies PPL-SPEC-001215 Checks the installed threshold overloads and
    the doubled-unary stop-point scale using exact public extrema. */
bool
threshold_interfaces() {
  const Variable x(0);
  Shape previous(1), current(1);
  previous.add_constraint(x >= 0);
  previous.add_constraint(x <= 0);
  current.add_constraint(x >= 0);
  current.add_constraint(2 * x <= 1);
  current.CC76_extrapolation_assign(previous);
  Coefficient n = 17, d = 19;
  bool attained = false;
  if (!current.maximize(x, n, d, attained) || !attained || 2 * n != d) {
    return false;
  }
  current = interval(0, 3);
  const std::forward_list<mpq_class> stops{0, 4, 8};
  current.CC76_extrapolation_assign(interval(0, 1), stops.begin(),
                                    stops.end());
  return current.OK() && endpoints(current, 0, 4) &&
         stops == std::forward_list<mpq_class>({0, 4, 8});
}

/*! @verifies PPL-SPEC-001216 Checks the installed default widening alias,
    token consumption, source preservation and a stable unbounded result. */
bool
semantic_interface() {
  Shape current = interval(0, 2);
  const Shape previous = interval(0, 1);
  unsigned tokens = 1;
  current.widening_assign(previous, &tokens);
  if (tokens != 0 || !endpoints(current, 0, 2)) {
    return false;
  }
  current.BHMZ05_widening_assign(previous);
  return current.OK() && current.bounds_from_below(Variable(0)) &&
         !current.bounds_from_above(Variable(0)) && endpoints(previous, 0, 1);
}

/*! @verifies PPL-SPEC-001217
    @verifies PPL-SPEC-001219 Checks installed limiting interfaces and a
    mathematically prescribed finite limit on an unstable unary bound. */
bool
limited_interfaces() {
  const Shape previous = interval(0, 1);
  Constraint_System limits;
  limits.insert(Variable(0) <= 5);
  for (unsigned method = 0; method != 2; ++method) {
    Shape current = interval(0, 3);
    if (method == 0) {
      current.limited_BHMZ05_extrapolation_assign(previous, limits);
    } else {
      current.limited_CC76_extrapolation_assign(previous, limits);
    }
    if (!current.OK() || !endpoints(current, 0, 5)) {
      return false;
    }
  }
  return endpoints(previous, 0, 1);
}

/*! @verifies PPL-SPEC-001218 Checks installed narrowing in the descending
    receiver/argument order, restoring finite previous endpoints. */
bool
narrowing_interface() {
  Shape current = interval(-1, 1);
  const Shape previous = interval(-2, 2);
  current.CC76_narrowing_assign(previous);
  return current.OK() && endpoints(current, -2, 2) &&
         endpoints(previous, -2, 2);
}
} // namespace

int
main() {
#ifdef PPL_OCTAGONAL_CONVERGENCE_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result = threshold_interfaces() && semantic_interface() &&
                      limited_interfaces() && narrowing_interface();
#ifdef PPL_OCTAGONAL_CONVERGENCE_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr << "Installed octagonal convergence interfaces failed.\n";
  }
  return result ? 0 : 1;
}
