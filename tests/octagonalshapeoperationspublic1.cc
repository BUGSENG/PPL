/* Installed octagonal descriptor and set-operation interfaces.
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
#define PPL_OCTAGONAL_OPERATIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <exception>
#include <iostream>
#include <stdexcept>

namespace PPL = Parma_Polyhedra_Library;

namespace {

using Shape = PPL::Octagonal_Shape<mpq_class>;
using Integer_Shape = PPL::Octagonal_Shape<mpz_class>;

struct Initialization {
  Initialization() {
#ifdef PPL_OCTAGONAL_OPERATIONS_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_OCTAGONAL_OPERATIONS_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

template <class Function>
bool
invalid_argument(Function function) {
  try {
    function();
  } catch (const std::invalid_argument&) {
    return true;
  }
  return false;
}

template <class T>
PPL::Octagonal_Shape<T>
interval(int lower, int upper) {
  const PPL::Variable x(0);
  PPL::Octagonal_Shape<T> value(1);
  value.add_constraint(x >= lower);
  value.add_constraint(x <= upper);
  return value;
}

/*! @verifies PPL-SPEC-001167 */
bool
adding_constraints() {
  const PPL::Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x + y == 2);
  PPL::Constraint_System rows;
  rows.insert(x >= 0);
  rows.insert(y >= 0);
  const PPL::Constraint_System before(rows);
  value.add_constraints(rows);
  Shape expected(2);
  expected.add_constraint(x + y == 2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 2);
  if (value != expected || rows != before) {
    return false;
  }
  {
    PPL::Constraint_System consumed;
    consumed.insert(2 * x <= 3);
    value.add_recycled_constraints(consumed);
  }
  expected.add_constraint(2 * x <= 3);
  const Shape saved(value);
  if (value != expected || !invalid_argument([&] {
        value.add_constraint(x < 1);
      }) ||
      !invalid_argument([&] {
        value.add_constraint(x + 2 * y <= 4);
      }) ||
      value != saved) {
    return false;
  }
  Integer_Shape half(1);
  half.add_constraint(2 * x == 1);
  return value.OK() &&
         half.relation_with(PPL::point(x, 2))
           .implies(PPL::Poly_Gen_Relation::subsumes()) &&
         !half.relation_with(PPL::point())
            .implies(PPL::Poly_Gen_Relation::subsumes());
}

/*! @verifies PPL-SPEC-001168 */
bool
adding_congruences() {
  const PPL::Variable x(0), y(1);
  Shape value(2);
  value.add_congruence((x + y %= 1) / 0);
  PPL::Congruence_System rows;
  rows.insert((x - y %= 0) / 0);
  const PPL::Congruence_System before(rows);
  value.add_congruences(rows);
  Shape expected(2);
  expected.add_constraint(2 * x == 1);
  expected.add_constraint(2 * y == 1);
  if (value != expected || rows != before) {
    return false;
  }
  {
    PPL::Congruence_System consumed;
    consumed.insert((2 * x %= 1) / 0);
    value.add_recycled_congruences(consumed);
  }
  const Shape saved(value);
  return value.OK() && value == expected && invalid_argument([&] {
           value.add_congruence((x %= 0) / 2);
         }) &&
         invalid_argument([&] {
           value.add_congruence((x + 2 * y %= 1) / 0);
         }) &&
         value == saved;
}

/*! @verifies PPL-SPEC-001169 */
bool
refining_constraints() {
  const PPL::Variable x(0), y(1);
  Shape value(2);
  value.refine_with_constraint(x < 1);
  PPL::Constraint_System rows;
  rows.insert(x >= 0);
  rows.insert(x + 2 * y <= -9);
  const PPL::Constraint_System before(rows);
  value.refine_with_constraints(rows);
  Shape expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 1);
  if (value != expected || rows != before) {
    return false;
  }
  PPL::Constraint_System false_rows;
  false_rows.insert(PPL::Linear_Expression(0) > 0);
  value.refine_with_constraints(false_rows);
  return value.OK() && value.is_empty();
}

/*! @verifies PPL-SPEC-001170 */
bool
refining_congruences() {
  const PPL::Variable x(0), y(1);
  Shape value(2);
  value.refine_with_congruence((x + y %= 1) / 0);
  PPL::Congruence_System rows;
  rows.insert((x %= 0) / 2);
  rows.insert((x + 2 * y %= 7) / 0);
  const PPL::Congruence_System before(rows);
  value.refine_with_congruences(rows);
  Shape expected(2);
  expected.add_constraint(x + y == 1);
  return value.OK() && value == expected && rows == before;
}

/*! @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172 */
bool
intersection_and_upper_bound() {
  const PPL::Variable x(0), y(1);
  Shape value(2), other(2);
  value.add_constraint(x - y == 1);
  value.add_constraint(y >= 0);
  value.add_constraint(y <= 2);
  other.add_constraint(x + y <= 3);
  const Shape other_before(other);
  value.intersection_assign(other);
  Shape expected(2);
  expected.add_constraint(x - y == 1);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 1);
  if (value != expected || other != other_before) {
    return false;
  }
  value.intersection_assign(value);
  if (value != expected) {
    return false;
  }
  Shape lower = interval<mpq_class>(-2, -1);
  const Shape upper = interval<mpq_class>(1, 3);
  const Shape upper_before(upper);
  lower.upper_bound_assign(upper);
  lower.upper_bound_assign(lower);
  return lower.OK() && lower == interval<mpq_class>(-2, 3) &&
         upper == upper_before;
}

/*! @verifies PPL-SPEC-001173 */
bool
real_exact_union() {
  Shape left = interval<mpq_class>(0, 1);
  const Shape touching = interval<mpq_class>(1, 2);
  const Shape touching_before(touching);
  if (!left.upper_bound_assign_if_exact(touching) ||
      left != interval<mpq_class>(0, 2) || touching != touching_before) {
    return false;
  }
  Shape separated = interval<mpq_class>(0, 1);
  const Shape separated_before(separated);
  const Shape remote = interval<mpq_class>(2, 3);
  return !separated.upper_bound_assign_if_exact(remote) &&
         separated == separated_before && separated.OK();
}

/*! @verifies PPL-SPEC-001174 */
bool
integer_exact_union() {
  const PPL::Variable x(0);
  Integer_Shape left = interval<mpz_class>(0, 0);
  const Integer_Shape one = interval<mpz_class>(1, 1);
  if (!left.integer_upper_bound_assign_if_exact(one) ||
      left != interval<mpz_class>(0, 1) ||
      !left.relation_with(PPL::point(x, 2))
         .implies(PPL::Poly_Gen_Relation::subsumes())) {
    return false;
  }
  Integer_Shape zero = interval<mpz_class>(0, 0);
  const Integer_Shape saved(zero);
  const Integer_Shape two = interval<mpz_class>(2, 2);
  if (zero.integer_upper_bound_assign_if_exact(two) || zero != saved) {
    return false;
  }
  Integer_Shape half(1);
  half.add_constraint(2 * x == 1);
  const Integer_Shape half_before(half);
  if (!half.integer_upper_bound_assign_if_exact(half) || !half.is_empty()) {
    return false;
  }
  return half_before.relation_with(PPL::point(x, 2))
           .implies(PPL::Poly_Gen_Relation::subsumes()) &&
         half.OK() && one == interval<mpz_class>(1, 1);
}

/*! @verifies PPL-SPEC-001175 */
bool
abstract_difference() {
  const PPL::Variable x(0), y(1);
  Shape value(2), boundary(2);
  value.add_constraint(x + y >= 0);
  value.add_constraint(x + y <= 2);
  boundary.add_constraint(x + y == 0);
  const Shape saved(value), boundary_before(boundary);
  value.difference_assign(boundary);
  if (value != saved || boundary != boundary_before) {
    return false;
  }
  value.difference_assign(value);
  return value.OK() && value.is_empty();
}

/*! @verifies PPL-SPEC-001176 */
bool
context_simplification() {
  const PPL::Variable x(0), y(1);
  Shape value(2), context(2);
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 2);
  value.add_constraint(x + y == 3);
  context.add_constraint(x >= 1);
  const Shape context_before(context);
  Shape wanted(value);
  wanted.intersection_assign(context);
  if (!value.simplify_using_context_assign(context) ||
      context != context_before) {
    return false;
  }
  Shape observed(value);
  observed.intersection_assign(context);
  if (observed != wanted) {
    return false;
  }
  const Shape before_alias(value);
  if (!value.simplify_using_context_assign(value)) {
    return false;
  }
  value.intersection_assign(before_alias);
  return value.OK() && value == before_alias;
}

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176 */
bool
dimensions_and_empty_states() {
  const PPL::Variable y(1);
  Shape value(1), other(2);
  const Shape saved(value);
  PPL::Constraint_System cs;
  cs.insert(y >= 0);
  PPL::Congruence_System cgs;
  cgs.insert((y %= 0) / 0);
  if (!invalid_argument([&] {
        value.add_constraint(y >= 0);
      }) ||
      !invalid_argument([&] {
        value.add_constraints(cs);
      }) ||
      !invalid_argument([&] {
        value.add_congruence((y %= 0) / 0);
      }) ||
      !invalid_argument([&] {
        value.add_congruences(cgs);
      }) ||
      !invalid_argument([&] {
        value.refine_with_constraint(y >= 0);
      }) ||
      !invalid_argument([&] {
        value.refine_with_constraints(cs);
      }) ||
      !invalid_argument([&] {
        value.refine_with_congruence((y %= 0) / 0);
      }) ||
      !invalid_argument([&] {
        value.refine_with_congruences(cgs);
      }) ||
      !invalid_argument([&] {
        value.intersection_assign(other);
      }) ||
      !invalid_argument([&] {
        value.upper_bound_assign(other);
      }) ||
      !invalid_argument([&] {
        value.upper_bound_assign_if_exact(other);
      }) ||
      !invalid_argument([&] {
        value.difference_assign(other);
      }) ||
      !invalid_argument([&] {
        value.simplify_using_context_assign(other);
      }) ||
      value != saved) {
    return false;
  }
  {
    PPL::Constraint_System consumed(cs);
    if (!invalid_argument([&] {
          value.add_recycled_constraints(consumed);
        })) {
      return false;
    }
  }
  {
    PPL::Congruence_System consumed(cgs);
    if (!invalid_argument([&] {
          value.add_recycled_congruences(consumed);
        })) {
      return false;
    }
  }
  if (value != saved) {
    return false;
  }
  Integer_Shape integer(1), integer_other(2);
  const Integer_Shape integer_before(integer);
  if (!invalid_argument([&] {
        integer.integer_upper_bound_assign_if_exact(integer_other);
      }) ||
      integer != integer_before) {
    return false;
  }
  Shape empty(2, PPL::EMPTY), universe(2);
  empty.upper_bound_assign(universe);
  if (empty != universe) {
    return false;
  }
  empty.intersection_assign(Shape(2, PPL::EMPTY));
  if (!empty.is_empty()) {
    return false;
  }
  Shape zero;
  const Shape zero_empty(0, PPL::EMPTY);
  zero.upper_bound_assign(zero_empty);
  if (zero.is_empty() || !zero.upper_bound_assign_if_exact(zero_empty)) {
    return false;
  }
  zero.difference_assign(zero);
  return zero.is_empty() && zero.space_dimension() == 0;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Floating_Environment {
  std::fenv_t saved;
  PPL::fpu_rounding_direction_type direction;
  bool valid;

  Floating_Environment()
    : direction(PPL::fpu_get_rounding_direction()),
      valid(std::feholdexcept(&saved) == 0) {
    if (valid) {
      PPL::fpu_set_rounding_direction(PPL::round_fpu_dir(PPL::ROUND_UP));
    }
  }

  ~Floating_Environment() {
    if (valid) {
      PPL::fpu_set_rounding_direction(direction);
      std::fesetenv(&saved);
    }
  }
};

template <class T>
bool
native_type() {
  const PPL::Variable x(0), y(1);
  PPL::Octagonal_Shape<T> value(2);
  value.add_constraint(x + y == 1);
  value.refine_with_constraint(x >= 0);
  value.refine_with_constraint(2 * x < 1);
  PPL::Octagonal_Shape<T> cut(2);
  cut.add_constraint(y >= 0);
  value.intersection_assign(cut);
  return value.OK() &&
         value.relation_with(PPL::point(y))
           .implies(PPL::Poly_Gen_Relation::subsumes()) &&
         value.relation_with(PPL::point(x + y, 2))
           .implies(PPL::Poly_Gen_Relation::subsumes()) &&
         PPL::fpu_get_rounding_direction() ==
           PPL::round_fpu_dir(PPL::ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001171 */
bool
native_runtime() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
  if (!environment.valid) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!native_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_type<long double>()) {
    return false;
  }
#endif
#endif
  return true;
}
} // namespace

int
main() {
  Initialization initialization;
  bool okay = false;
  try {
    okay = adding_constraints() && adding_congruences() &&
           refining_constraints() && refining_congruences() &&
           intersection_and_upper_bound() && real_exact_union() &&
           integer_exact_union() && abstract_difference() &&
           context_simplification() && dimensions_and_empty_states() &&
           native_runtime();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (!okay) {
    std::cerr << "Installed octagonal operations failed.\n";
  }
  return okay ? 0 : 1;
}
