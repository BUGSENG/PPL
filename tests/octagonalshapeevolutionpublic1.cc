/* Installed octagonal evolution interfaces.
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
#define PPL_OCTAGONAL_EVOLUTION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = Octagonal_Shape<mpq_class>;

bool
bound(const Shape& value, const Linear_Expression& expression, bool upper,
      const mpq_class& expected) {
  Coefficient n = 17, d = 19;
  bool attained = false;
  const bool finite = upper ? value.maximize(expression, n, d, attained)
                            : value.minimize(expression, n, d, attained);
  if (!finite || !attained || d <= 0) {
    return false;
  }
  mpq_class observed;
  assign_r(observed.get_num(), n, ROUND_NOT_NEEDED);
  assign_r(observed.get_den(), d, ROUND_NOT_NEEDED);
  observed.canonicalize();
  return observed == expected;
}

bool
includes(const Shape& value, const Linear_Expression& coordinates,
         int divisor = 1) {
  return value.relation_with(point(coordinates, divisor))
    .implies(Poly_Gen_Relation::subsumes());
}

Shape
segment() {
  const Variable x(0);
  Shape value(1);
  value.add_constraint(3 * x >= 1);
  value.add_constraint(3 * x <= 7);
  return value;
}

/*! @verifies PPL-SPEC-001222 */
bool
common_time_ray() {
  const Variable x(0), y(1);
  Shape value(2), rate(2);
  value.add_constraint(x == 1);
  value.add_constraint(y == 2);
  rate.add_constraint(x == 1);
  rate.add_constraint(y == -1);
  const Shape saved(rate);
  value.time_elapse_assign(rate);
  if (!value.OK() || value.space_dimension() != 2 || rate != saved ||
      !bound(value, x, false, 1) || !bound(value, y, true, 2) ||
      !bound(value, x + y, false, 3) || !bound(value, x + y, true, 3) ||
      value.bounds_from_above(x) || value.bounds_from_below(y)) {
    return false;
  }
  Shape zero_rate(2);
  zero_rate.add_constraint(x == 0);
  zero_rate.add_constraint(y == 0);
  const Shape before(value);
  value.time_elapse_assign(zero_rate);
  if (value != before || !value.OK()) {
    return false;
  }
  Shape self(2);
  self.add_constraint(x == 1);
  self.add_constraint(y == 2);
  self.time_elapse_assign(self);
  if (!self.OK() || !includes(self, x + 2 * y) ||
      !includes(self, 2 * x + 4 * y)) {
    return false;
  }
  Shape empty_rate(2, EMPTY);
  value.time_elapse_assign(empty_rate);
  if (!value.is_empty() || empty_rate.space_dimension() != 2 ||
      !empty_rate.is_empty()) {
    return false;
  }
  Shape zero(0);
  zero.time_elapse_assign(zero);
  if (zero.space_dimension() != 0 || zero.is_empty()) {
    return false;
  }
  Shape wrong(3), receiver = segment();
  const Shape retained(receiver);
  bool rejected = false;
  try {
    receiver.time_elapse_assign(wrong);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected && receiver == retained && wrong.space_dimension() == 3 &&
         wrong.is_universe();
}

/*! @verifies PPL-SPEC-001223 */
bool
integer_point_preservation() {
  const Variable x(0);
  const Shape entry = segment();
  for (auto complexity :
       {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    Shape result(entry);
    result.drop_some_non_integer_points(complexity);
    if (!result.OK() || result.space_dimension() != 1 ||
        !entry.contains(result) || !includes(result, x) ||
        !includes(result, 2 * x)) {
      return false;
    }
    Shape integral(1);
    integral.add_constraint(x >= -1);
    integral.add_constraint(x <= 2);
    const Shape original(integral);
    integral.drop_some_non_integer_points(complexity);
    if (integral != original || !integral.OK()) {
      return false;
    }
  }
  return bound(entry, x, false, mpq_class(1, 3)) &&
         bound(entry, x, true, mpq_class(7, 3));
}

/*! @verifies PPL-SPEC-001224 */
bool
mixed_integer_real_fibers() {
  const Variable x(0), y(1);
  Shape entry(2);
  entry.add_constraint(3 * x >= 1);
  entry.add_constraint(3 * x <= 7);
  entry.add_constraint(2 * y >= -1);
  entry.add_constraint(2 * y <= 3);
  const Variables_Set selected(x), saved(selected);
  for (auto complexity :
       {POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    Shape result(entry);
    result.drop_some_non_integer_points(selected, complexity);
    if (!result.OK() || !entry.contains(result) ||
        !includes(result, 2 * x - y, 2) ||
        !includes(result, 4 * x + 3 * y, 2) || selected != saved) {
      return false;
    }
    result = entry;
    result.drop_some_non_integer_points(Variables_Set(), complexity);
    if (result != entry) {
      return false;
    }
  }
  for (bool empty : {false, true}) {
    Shape result(empty ? Shape(2, EMPTY) : entry);
    const Shape before(result);
    bool rejected = false;
    try {
      result.drop_some_non_integer_points(Variables_Set(Variable(2)));
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || result != before || !result.OK()) {
      return false;
    }
  }
  return selected == saved;
}

/*! @verifies PPL-SPEC-001225 */
bool
guarded_machine_results() {
#if !defined(PPL_GMP_INTEGERS) && PPL_COEFFICIENT_BITS < 16
  const Variable x(0);
  Shape value(1);
  value.add_constraint(x == 1);
  const Shape saved(value);
  value.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  return value.OK() && value == saved;
#else
  const Variable x(0), y(1);
  Shape entry(2);
  entry.add_constraint(x >= 256);
  entry.add_constraint(x <= 260);
  entry.add_constraint(y == 11);
  const Shape saved(entry);
  const Variables_Set selected(x), saved_selected(selected);
  Constraint_System guard;
  guard.insert(x >= 2);
  guard.insert(x <= 3);
  const Constraint_System saved_guard(guard);
  for (bool individually : {false, true}) {
    for (unsigned threshold : {0U, 16U}) {
      Shape result(entry);
      result.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &guard,
                         threshold, individually);
      if (!result.OK() || result.space_dimension() != 2 ||
          !includes(result, 2 * x + 11 * y) ||
          !includes(result, 3 * x + 11 * y) || guard != saved_guard ||
          selected != saved_selected) {
        return false;
      }
    }
  }
  Shape within(2);
  within.add_constraint(x >= 2);
  within.add_constraint(x <= 3);
  within.add_constraint(y == 11);
  const Shape within_before(within);
  within.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE, &guard);
  if (!within.OK() || !includes(within, 2 * x + 11 * y) ||
      !includes(within, 3 * x + 11 * y)) {
    return false;
  }
  Shape undefined(entry);
  undefined.wrap_assign(selected, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED,
                        &guard);
  if (!undefined.OK() || !includes(undefined, 2 * x + 11 * y) ||
      !includes(undefined, 3 * x + 11 * y)) {
    return false;
  }
  Shape identity(entry);
  identity.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  if (identity != entry) {
    return false;
  }
  Constraint_System impossible;
  impossible.insert(Linear_Expression(0) >= 1);
  identity.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                       &impossible);
  if (!identity.is_empty()) {
    return false;
  }
  bool rejected = false;
  Shape invalid(entry);
  try {
    invalid.wrap_assign(Variables_Set(Variable(2)), BITS_8, UNSIGNED,
                        OVERFLOW_WRAPS);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  return rejected && invalid == entry && entry == saved &&
         within_before.space_dimension() == 2 && guard == saved_guard &&
         selected == saved_selected;
#endif
}

/*! @verifies PPL-SPEC-001226 */
bool
topological_identity() {
  const Variable x(0), y(1);
  for (unsigned dimension : {0U, 2U}) {
    for (auto kind : {EMPTY, UNIVERSE}) {
      Shape value(dimension, kind);
      const Shape saved(value);
      value.topological_closure_assign();
      value.topological_closure_assign();
      if (value.space_dimension() != dimension || value != saved ||
          !value.OK()) {
        return false;
      }
    }
  }
  Shape line(2);
  line.add_constraint(x + y == 1);
  const Shape saved(line);
  line.topological_closure_assign();
  if (line != saved || !line.OK()) {
    return false;
  }
  Shape inconsistent(2);
  inconsistent.add_constraint(x <= 0);
  inconsistent.add_constraint(x >= 1);
  inconsistent.topological_closure_assign();
  return inconsistent.is_empty() && inconsistent.OK();
}
} // namespace

int
main() {
#ifdef PPL_OCTAGONAL_EVOLUTION_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result = common_time_ray() && integer_point_preservation() &&
                      mixed_integer_real_fibers() &&
                      guarded_machine_results() && topological_identity();
#ifdef PPL_OCTAGONAL_EVOLUTION_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr << "Installed octagonal evolution interfaces failed.\n";
  }
  return result ? 0 : 1;
}
