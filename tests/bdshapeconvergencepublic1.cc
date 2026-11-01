/* Installed bounded-difference convergence interfaces.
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
#define PPL_BD_CONVERGENCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <forward_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;

Shape
interval(int lower, int upper) {
  const Variable x(0);
  Shape value(1);
  value.add_constraint(x >= lower);
  value.add_constraint(x <= upper);
  return value;
}

bool
endpoint(const Shape& value, const Linear_Expression& expression, bool upper,
         mpq_class& result) {
  Coefficient numerator = 17, denominator = 19;
  bool attained = false;
  const bool finite =
    upper ? value.maximize(expression, numerator, denominator, attained)
          : value.minimize(expression, numerator, denominator, attained);
  if (!finite || !attained || denominator <= 0) {
    return false;
  }
  mpq_class divisor;
  assign_r(result, numerator, ROUND_NOT_NEEDED);
  assign_r(divisor, denominator, ROUND_NOT_NEEDED);
  result /= divisor;
  result.canonicalize();
  return true;
}

bool
bound(const Shape& value, const Linear_Expression& expression, bool upper,
      const mpq_class& expected) {
  mpq_class actual;
  return endpoint(value, expression, upper, actual) && actual == expected;
}

bool
endpoints(const Shape& value, int lower, int upper) {
  const Variable x(0);
  return value.relation_with(point(lower * x))
           .implies(Poly_Gen_Relation::subsumes()) &&
         value.relation_with(point(upper * x))
           .implies(Poly_Gen_Relation::subsumes());
}

template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*! @verifies PPL-SPEC-001120 */
bool
explicit_thresholds() {
  const Variable x(0);
  const Shape previous = interval(-1, 1);
  const std::forward_list<mpq_class> thresholds{-4, 0, 4};
  Shape value = interval(-3, 3);
  value.CC76_extrapolation_assign(previous, thresholds.begin(),
                                  thresholds.end());
  return value.OK() && bound(value, x, false, -4) &&
         bound(value, x, true, 4) && bound(previous, x, false, -1) &&
         bound(previous, x, true, 1) &&
         thresholds == std::forward_list<mpq_class>({-4, 0, 4});
}

/*! @verifies PPL-SPEC-001121 */
bool
default_thresholds_and_delay() {
  const Variable x(0);
  const Shape previous = interval(-1, 1);
  Shape value = interval(-3, 3);
  unsigned tokens = 1;
  value.CC76_extrapolation_assign(previous, &tokens);
  if (tokens != 0 || !bound(value, x, false, -3) ||
      !bound(value, x, true, 3)) {
    return false;
  }
  value.CC76_extrapolation_assign(previous);
  if (!value.OK() || !value.is_universe()) {
    return false;
  }
  value = previous;
  tokens = 2;
  value.CC76_extrapolation_assign(previous, &tokens);
  return tokens == 2 && bound(value, x, false, -1) &&
         bound(value, x, true, 1) && bound(previous, x, false, -1) &&
         bound(previous, x, true, 1);
}

/*! @verifies PPL-SPEC-001122 */
bool
relational_widening() {
  const Variable x(0), y(1);
  Shape value(2), previous(2);
  value.add_constraint(x - y == 1);
  value.add_constraint(y >= -3);
  value.add_constraint(y <= 3);
  previous.add_constraint(x - y == 1);
  previous.add_constraint(y >= -1);
  previous.add_constraint(y <= 1);
  value.BHMZ05_widening_assign(previous);
  if (!value.OK() || !bound(value, x - y, false, 1) ||
      !bound(value, x - y, true, 1) ||
      !value.relation_with(point(-2 * x - 3 * y))
         .implies(Poly_Gen_Relation::subsumes()) ||
      !value.relation_with(point(4 * x + 3 * y))
         .implies(Poly_Gen_Relation::subsumes()) ||
      !bound(previous, y, false, -1) || !bound(previous, y, true, 1)) {
    return false;
  }
  Shape stable(previous);
  stable.BHMZ05_widening_assign(stable);
  return stable.OK() && bound(stable, y, false, -1) &&
         bound(stable, y, true, 1) && bound(stable, x - y, false, 1) &&
         bound(stable, x - y, true, 1);
}

/*! @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001127 */
bool
limiting_constraints() {
  const Variable x(0);
  const Shape previous = interval(-1, 1);
  Constraint_System limits;
  limits.insert(x >= -5);
  limits.insert(x <= 5);
  const std::string saved_limits = record(limits);
  for (unsigned method = 0; method != 3; ++method) {
    Shape value = interval(-3, 3);
    if (method == 0) {
      value.limited_BHMZ05_extrapolation_assign(previous, limits);
    } else if (method == 1) {
      value.limited_CC76_extrapolation_assign(previous, limits);
    } else {
      value.limited_H79_extrapolation_assign(previous, limits);
    }
    mpq_class lower, upper;
    if (!value.OK() || !endpoints(value, -3, 3) ||
        !endpoint(value, x, false, lower) || lower < -5 ||
        !endpoint(value, x, true, upper) || upper > 5 ||
        record(limits) != saved_limits) {
      return false;
    }
  }
  return bound(previous, x, false, -1) && bound(previous, x, true, 1);
}

/*! @verifies PPL-SPEC-001124 */
bool
complete_finite_previous_bounds() {
  const Variable x(0);
  const Shape previous = interval(-5, 5);
  Shape value = interval(-3, 3);
  value.CC76_narrowing_assign(previous);
  if (!value.OK() || !bound(value, x, false, -5) ||
      !bound(value, x, true, 5)) {
    return false;
  }
  value = interval(-3, 3);
  value.CC76_narrowing_assign(Shape(1));
  return value.OK() && bound(value, x, false, -3) &&
         bound(value, x, true, 3) && bound(previous, x, false, -5) &&
         bound(previous, x, true, 5);
}

/*! @verifies PPL-SPEC-001126 */
bool
polyhedral_widening_alias() {
  const Variable x(0);
  const Shape previous = interval(-1, 1);
  Shape direct = interval(-3, 3), alias(direct);
  direct.H79_widening_assign(previous);
  alias.widening_assign(previous);
  if (!direct.OK() || !alias.OK() || direct != alias ||
      !endpoints(direct, -3, 3)) {
    return false;
  }
  direct = interval(-3, 3);
  alias = direct;
  unsigned direct_tokens = 2, alias_tokens = 2;
  direct.H79_widening_assign(previous, &direct_tokens);
  alias.widening_assign(previous, &alias_tokens);
  return direct.OK() && alias.OK() && direct == alias &&
         direct_tokens == alias_tokens && direct_tokens <= 2 &&
         bound(direct, x, false, -3) && bound(direct, x, true, 3) &&
         bound(previous, x, false, -1) && bound(previous, x, true, 1);
}

/*! @verifies PPL-SPEC-001120
    @verifies PPL-SPEC-001121
    @verifies PPL-SPEC-001122
    @verifies PPL-SPEC-001123
    @verifies PPL-SPEC-001124
    @verifies PPL-SPEC-001125
    @verifies PPL-SPEC-001126
    @verifies PPL-SPEC-001127 */
bool
rejected_dimensions() {
  const Variable x(0);
  const Shape previous(2);
  const std::forward_list<mpq_class> thresholds{-4, 0, 4};
  Constraint_System limits;
  limits.insert(x <= 5);
  for (unsigned method = 0; method != 9; ++method) {
    Shape value = interval(-3, 3);
    unsigned tokens = 3;
    bool rejected = false;
    try {
      switch (method) {
      case 0:
        value.CC76_extrapolation_assign(previous, thresholds.begin(),
                                        thresholds.end(), &tokens);
        break;
      case 1:
        value.CC76_extrapolation_assign(previous, &tokens);
        break;
      case 2:
        value.BHMZ05_widening_assign(previous, &tokens);
        break;
      case 3:
        value.limited_BHMZ05_extrapolation_assign(previous, limits, &tokens);
        break;
      case 4:
        value.CC76_narrowing_assign(previous);
        break;
      case 5:
        value.limited_CC76_extrapolation_assign(previous, limits, &tokens);
        break;
      case 6:
        value.H79_widening_assign(previous, &tokens);
        break;
      case 7:
        value.widening_assign(previous, &tokens);
        break;
      default:
        value.limited_H79_extrapolation_assign(previous, limits, &tokens);
        break;
      }
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || !value.OK() || tokens != 3 ||
        !bound(value, x, false, -3) || !bound(value, x, true, 3)) {
      return false;
    }
  }
  return previous.space_dimension() == 2 && previous.is_universe();
}
} // namespace

int
main() {
#ifdef PPL_BD_CONVERGENCE_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result = explicit_thresholds() &&
                      default_thresholds_and_delay() &&
                      relational_widening() && limiting_constraints() &&
                      complete_finite_previous_bounds() &&
                      polyhedral_widening_alias() && rejected_dimensions();
#ifdef PPL_BD_CONVERGENCE_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr
      << "Installed bounded-difference convergence interfaces failed.\n";
  }
  return result ? 0 : 1;
}
