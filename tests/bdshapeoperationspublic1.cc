/* Installed bounded-difference adding, refinement and set operations.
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
#define PPL_BD_OPERATIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;

template <typename T>
bool
bound(const BD_Shape<T>& shape, const Linear_Expression& expression,
      bool upper, const mpq_class& expected) {
  Coefficient numerator = 17, denominator = 19;
  bool attained = false;
  const bool finite =
    upper ? shape.maximize(expression, numerator, denominator, attained)
          : shape.minimize(expression, numerator, denominator, attained);
  if (!finite || !attained || denominator <= 0) {
    return false;
  }
  mpq_class observed;
  assign_r(observed.get_num(), numerator, ROUND_NOT_NEEDED);
  assign_r(observed.get_den(), denominator, ROUND_NOT_NEEDED);
  observed.canonicalize();
  return observed == expected;
}

template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

template <typename T = mpq_class>
BD_Shape<T>
interval(int lower, int upper) {
  const Variable x(0);
  Generator_System points;
  points.insert(point(lower * x));
  points.insert(point(upper * x));
  return BD_Shape<T>(points);
}

/*! @verifies PPL-SPEC-001090 */
bool
constraint_addition() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(2 * x >= 1);
  value.add_constraint(x <= 3);
  Constraint_System source;
  source.insert(y - x >= -1);
  source.insert(y - x <= 2);
  const std::string saved_source = record(source);
  value.add_constraints(source);
  Constraint_System recycled;
  recycled.insert(y >= 0);
  recycled.insert(y <= 4);
  value.add_recycled_constraints(recycled);
  if (!value.OK() || !bound(value, x, false, mpq_class(1, 2)) ||
      !bound(value, x, true, 3) || !bound(value, y, false, 0) ||
      !bound(value, y, true, 4) || !bound(value, x - y, false, -2) ||
      !bound(value, x - y, true, 1) || record(source) != saved_source) {
    return false;
  }
  const Shape saved(value);
  try {
    value.add_constraint(x + y <= 2);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value == saved;
}

/*! @verifies PPL-SPEC-001091 */
bool
congruence_addition() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_congruence((2 * x %= 1) / 0);
  Congruence_System source;
  source.insert((y - x %= 1) / 0);
  const std::string saved_source = record(source);
  value.add_congruences(source);
  Congruence_System recycled;
  recycled.insert((2 * y %= 3) / 0);
  value.add_recycled_congruences(recycled);
  const Shape saved(value);
  try {
    value.add_congruence((x %= 0) / 2);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.OK() && value == saved && record(source) == saved_source &&
         bound(value, x, false, mpq_class(1, 2)) &&
         bound(value, x, true, mpq_class(1, 2)) &&
         bound(value, y, false, mpq_class(3, 2)) &&
         bound(value, y, true, mpq_class(3, 2));
}

/*! @verifies PPL-SPEC-001092
    @verifies PPL-SPEC-001093 */
bool
conservative_refinement() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 4);
  value.add_constraint(y >= 0);
  value.add_constraint(y <= 4);
  value.refine_with_constraint(x > 1);
  Constraint_System source;
  source.insert(y < 3);
  source.insert(x + y < 2);
  const std::string saved_source = record(source);
  value.refine_with_constraints(source);
  if (!bound(value, x, false, 1) || !bound(value, x, true, 4) ||
      !bound(value, y, false, 0) || !bound(value, y, true, 3) ||
      record(source) != saved_source) {
    return false;
  }
  const Shape before_proper(value);
  value.refine_with_congruence((x %= 1) / 2);
  if (value != before_proper) {
    return false;
  }
  Congruence_System equalities;
  equalities.insert((y - x %= 1) / 0);
  const std::string saved_equalities = record(equalities);
  value.refine_with_congruences(equalities);
  if (!value.OK() || !bound(value, x, false, 1) ||
      !bound(value, x, true, 2) || !bound(value, y, false, 2) ||
      !bound(value, y, true, 3) || record(equalities) != saved_equalities) {
    return false;
  }
  value.refine_with_congruence((0 * x %= 1) / 2);
  return value.is_empty();
}

/*! @verifies PPL-SPEC-001094
    @verifies PPL-SPEC-001095 */
bool
coordinate_forgetting() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x - y == 1);
  value.add_constraint(y - z == 2);
  value.add_constraint(z >= 0);
  value.add_constraint(z <= 1);
  value.unconstrain(y);
  if (value.space_dimension() != 3 || !value.OK() ||
      value.bounds_from_above(y) || value.bounds_from_below(y) ||
      !bound(value, x - z, false, 3) || !bound(value, x - z, true, 3) ||
      !bound(value, x, false, 3) || !bound(value, x, true, 4)) {
    return false;
  }
  Variables_Set selected;
  selected.insert(x);
  selected.insert(z);
  value.unconstrain(selected);
  return value.space_dimension() == 3 && value.is_universe();
}

/*! @verifies PPL-SPEC-001096
    @verifies PPL-SPEC-001097
    @verifies PPL-SPEC-001098
    @verifies PPL-SPEC-001099 */
bool
intersections_and_upper_bounds() {
  const Variable x(0);
  const Shape right = interval(1, 3);
  Shape meet = interval(0, 2), hull(meet);
  meet.intersection_assign(right);
  hull.upper_bound_assign(right);
  if (!bound(meet, x, false, 1) || !bound(meet, x, true, 2) ||
      !bound(hull, x, false, 0) || !bound(hull, x, true, 3) ||
      !bound(right, x, false, 1) || !bound(right, x, true, 3)) {
    return false;
  }
  Shape adjacent = interval(0, 1);
  if (!adjacent.upper_bound_assign_if_exact(interval(1, 2)) ||
      !bound(adjacent, x, false, 0) || !bound(adjacent, x, true, 2)) {
    return false;
  }
  Shape separated = interval(0, 1);
  if (separated.upper_bound_assign_if_exact(interval(2, 3)) ||
      !bound(separated, x, false, 0) || !bound(separated, x, true, 1)) {
    return false;
  }
  auto integer = interval<mpz_class>(0, 0);
  if (!integer.integer_upper_bound_assign_if_exact(
        interval<mpz_class>(1, 1)) ||
      !bound(integer, x, false, 0) || !bound(integer, x, true, 1)) {
    return false;
  }
  auto integer_gap = interval<mpz_class>(0, 0);
  return !integer_gap.integer_upper_bound_assign_if_exact(
           interval<mpz_class>(2, 2)) &&
         bound(integer_gap, x, false, 0) && bound(integer_gap, x, true, 0);
}

/*! @verifies PPL-SPEC-001100
    @verifies PPL-SPEC-001101 */
bool
difference_and_context() {
  const Variable x(0);
  Shape value = interval(0, 4);
  value.difference_assign(interval(2, 6));
  if (!bound(value, x, false, 0) || !bound(value, x, true, 2)) {
    return false;
  }
  const Shape& alias = value;
  value.difference_assign(alias);
  if (!value.is_empty()) {
    return false;
  }
  Shape simplified = interval(1, 2);
  const Shape context = interval(0, 3);
  if (!simplified.simplify_using_context_assign(context) ||
      !simplified.relation_with(point(x)).implies(
        Poly_Gen_Relation::subsumes()) ||
      !simplified.relation_with(point(2 * x))
         .implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  simplified.intersection_assign(context);
  return simplified.OK() && bound(simplified, x, false, 1) &&
         bound(simplified, x, true, 2) && bound(context, x, false, 0) &&
         bound(context, x, true, 3);
}
} // namespace

int
main() {
#ifdef PPL_BD_OPERATIONS_MANUAL_INITIALIZATION
  initialize();
#endif
  bool ok;
  try {
    ok = constraint_addition() && congruence_addition() &&
         conservative_refinement() && coordinate_forgetting() &&
         intersections_and_upper_bounds() && difference_and_context();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    ok = false;
  }
#ifdef PPL_BD_OPERATIONS_MANUAL_INITIALIZATION
  finalize();
#endif
  return ok ? 0 : 1;
}
