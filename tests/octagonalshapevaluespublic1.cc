/* Installed octagonal values and foundational queries.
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
#define PPL_OCTAGONAL_VALUES_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <cfenv>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <type_traits>

namespace PPL = Parma_Polyhedra_Library;

namespace {

using Shape = PPL::Octagonal_Shape<mpq_class>;
using Integer_Shape = PPL::Octagonal_Shape<mpz_class>;
const PPL::Complexity_Class complexities[] = {
  PPL::ANY_COMPLEXITY, PPL::SIMPLEX_COMPLEXITY, PPL::POLYNOMIAL_COMPLEXITY};

struct Initialization {
  Initialization() {
#ifdef PPL_OCTAGONAL_VALUES_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  ~Initialization() {
#ifdef PPL_OCTAGONAL_VALUES_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

mpq_class
observed_ratio(const PPL::Coefficient& numerator,
               const PPL::Coefficient& denominator) {
  mpq_class n, d;
  PPL::assign_r(n, numerator, PPL::ROUND_NOT_NEEDED);
  PPL::assign_r(d, denominator, PPL::ROUND_NOT_NEEDED);
  if (d <= 0) {
    throw std::logic_error("Nonpositive rational output denominator.");
  }
  mpq_class value = n / d;
  value.canonicalize();
  return value;
}

template <class T>
bool
extremum(const PPL::Octagonal_Shape<T>& shape,
         const PPL::Linear_Expression& objective, bool upper,
         const mpq_class& expected) {
  PPL::Coefficient n = 17, d = 19;
  bool attained = false;
  const bool finite = upper ? shape.maximize(objective, n, d, attained)
                            : shape.minimize(objective, n, d, attained);
  return finite && attained && observed_ratio(n, d) == expected;
}

Shape
segment() {
  const PPL::Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x + y == 1);
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 1);
  return value;
}

/*! @verifies PPL-SPEC-001146
 * @verifies PPL-SPEC-001147
 * @verifies PPL-SPEC-001153
 * @verifies PPL-SPEC-001155 */
bool
real_carrier_and_dimensions() {
  static_assert(std::is_same_v<Shape::coefficient_type_base, mpq_class>);
  static_assert(
    std::is_same_v<Integer_Shape::coefficient_type_base, mpz_class>);
  const Shape zero, zero_empty(0, PPL::EMPTY), universe(2),
    empty(2, PPL::EMPTY);
  if (Shape::max_space_dimension() == 0 ||
      Integer_Shape::max_space_dimension() == 0 ||
      zero.space_dimension() != 0 || zero.affine_dimension() != 0 ||
      !zero.is_universe() || zero.is_empty() || !zero.is_bounded() ||
      !zero.is_discrete() || !zero.contains_integer_point() ||
      !zero.is_topologically_closed() || !zero_empty.is_empty() ||
      zero_empty.contains_integer_point() || !empty.is_bounded() ||
      !empty.is_discrete() || empty.affine_dimension() != 0 ||
      universe.affine_dimension() != 2 || universe.is_bounded() ||
      universe.is_discrete()) {
    return false;
  }
  const PPL::Variable x(0), y(1);
  Integer_Shape half(2);
  half.add_constraint(2 * x == 1);
  half.add_constraint(y == 0);
  if (half.space_dimension() != 2 || half.affine_dimension() != 0 ||
      !half.is_discrete() || !half.is_bounded() || half.is_empty() ||
      half.contains_integer_point() ||
      !half.relation_with(PPL::point(x, 2))
         .implies(PPL::Poly_Gen_Relation::subsumes()) ||
      !extremum(half, x, true, mpq_class(1, 2)) ||
      !extremum(half, 2 * x + 3, false, 4) || universe.constrains(x) ||
      !empty.constrains(y)) {
    return false;
  }
  typename Shape::coefficient_type infinite;
  PPL::assign_r(infinite, PPL::PLUS_INFINITY, PPL::ROUND_NOT_NEEDED);
  if (!PPL::is_plus_infinity(infinite)) {
    return false;
  }
  try {
    (void)universe.constrains(PPL::Variable(2));
    return false;
  } catch (const std::invalid_argument&) {
  }
  return half.OK() && zero.OK() && zero_empty.OK();
}

/*! @verifies PPL-SPEC-001148
 * @verifies PPL-SPEC-001150 */
bool
owned_values_and_exchange() {
  const PPL::Variable x(0), y(1);
  const Shape source = segment();
  for (auto complexity : complexities) {
    Shape copy(source, complexity), assigned(3, PPL::EMPTY);
    if (&(assigned = copy) != &assigned || assigned.space_dimension() != 2) {
      return false;
    }
    const Shape* alias = &assigned;
    assigned = *alias;
    assigned.add_constraint(x <= 0);
    if (!extremum(copy, x, true, 1) || !extremum(source, y, true, 1) ||
        !extremum(assigned, y, true, 1)) {
      return false;
    }
    Shape other(3, PPL::EMPTY);
    assigned.m_swap(other);
    if (assigned.space_dimension() != 3 || !assigned.is_empty() ||
        other.space_dimension() != 2 || !extremum(other, x, false, 0)) {
      return false;
    }
    PPL::swap(assigned, other);
    assigned.m_swap(assigned);
    PPL::swap(assigned, assigned);
    if (other.space_dimension() != 3 || !other.is_empty() ||
        !extremum(assigned, x + y, true, 1) || !assigned.OK()) {
      return false;
    }
  }
  Shape survivor;
  {
    const Shape temporary(source);
    survivor = temporary;
  }
  return survivor == source && extremum(survivor, x, false, 0) &&
         extremum(survivor, x, true, 1);
}

/*! @verifies PPL-SPEC-001149 */
bool
outward_coefficient_conversion() {
  const PPL::Variable x(0);
  Shape source(1);
  source.add_constraint(3 * x >= 1);
  source.add_constraint(3 * x <= 4);
  const Shape saved(source);
  for (auto complexity : complexities) {
    const Integer_Shape integer(source, complexity);
    const Shape restored(integer, complexity);
    if (!restored.contains(source) || !extremum(restored, x, false, 0) ||
        !extremum(restored, x, true, mpq_class(3, 2)) ||
        !extremum(source, x, false, mpq_class(1, 3)) ||
        !extremum(source, x, true, mpq_class(4, 3))) {
      return false;
    }
    const Shape empty(Integer_Shape(2, PPL::EMPTY), complexity);
    if (empty.space_dimension() != 2 || !empty.is_empty()) {
      return false;
    }
  }
  return source == saved && source.OK();
}

/*! @verifies PPL-SPEC-001151
 * @verifies PPL-SPEC-001152 */
bool
descriptor_construction() {
  const PPL::Variable x(0), y(1);
  PPL::Constraint_System cs;
  cs.insert(x + y == 1);
  cs.insert(x - y <= 1);
  cs.insert(x - y >= -1);
  const Shape value(cs);
  if (Shape::can_recycle_constraint_systems() ||
      Shape::can_recycle_congruence_systems() ||
      value.space_dimension() != 2 || !extremum(value, x + y, true, 1) ||
      !extremum(value, x + y, false, 1) || !extremum(value, x, false, 0) ||
      !extremum(value, y, true, 1)) {
    return false;
  }
  PPL::Congruence_System cgs;
  cgs.insert((x + y %= 1) / 0);
  cgs.insert((x - y %= 0) / 0);
  const Integer_Shape half(cgs);
  if (!extremum(half, x, true, mpq_class(1, 2)) ||
      !extremum(half, y, false, mpq_class(1, 2)) ||
      half.contains_integer_point()) {
    return false;
  }
  PPL::Constraint_System unsupported(cs);
  unsupported.insert(x + 2 * y <= 3);
  try {
    const Shape rejected(unsupported);
    return false;
  } catch (const std::invalid_argument&) {
  }
  PPL::Congruence_System periodic;
  periodic.insert((x %= 1) / 2);
  try {
    const Shape rejected(periodic);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return cs.space_dimension() == 2 && cgs.space_dimension() == 2 &&
         value.OK() && half.OK();
}

/*! @verifies PPL-SPEC-001154 */
bool
owned_exact_exports() {
  const PPL::Variable x(0), y(1);
  PPL::Constraint_System defining, minimal;
  PPL::Congruence_System affine, affine_minimal;
  {
    Shape source = segment();
    defining = source.constraints();
    minimal = source.minimized_constraints();
    affine = source.congruences();
    affine_minimal = source.minimized_congruences();
    source = Shape(0, PPL::EMPTY);
  }
  const Shape restored(defining), reduced(minimal), hull(affine),
    minimal_hull(affine_minimal);
  if (restored != reduced || restored.space_dimension() != 2 ||
      !extremum(restored, x, false, 0) || !extremum(restored, x, true, 1) ||
      !extremum(restored, y, false, 0) || !extremum(restored, y, true, 1) ||
      !extremum(restored, x + y, true, 1) ||
      !extremum(restored, x + y, false, 1) || hull != minimal_hull ||
      hull.affine_dimension() != 1 || !extremum(hull, x + y, true, 1) ||
      hull.bounds_from_above(x)) {
    return false;
  }
  Integer_Shape half(1);
  half.add_constraint(2 * x == 1);
  const Shape half_export(half.constraints());
  return extremum(half_export, x, false, mpq_class(1, 2)) &&
         extremum(half_export, x, true, mpq_class(1, 2));
}

/*! @verifies PPL-SPEC-001155
 * @verifies PPL-SPEC-001156
 * @verifies PPL-SPEC-001157
 * @verifies PPL-SPEC-001158
 * @verifies PPL-SPEC-001159 */
bool
classifications_and_relations() {
  const PPL::Variable x(0), y(1);
  const Shape value = segment(), empty(2, PPL::EMPTY), universe(2);
  Shape equivalent(value), separate(2);
  equivalent.add_constraint(x - y <= 1);
  separate.add_constraint(x + y >= 2);
  if (!value.is_bounded() || value.is_discrete() ||
      !value.contains_integer_point() || !value.is_topologically_closed() ||
      !value.constrains(x) || !value.constrains(y) ||
      value.affine_dimension() != 1 || !(value == equivalent) ||
      value != equivalent || value.hash_code() != equivalent.hash_code() ||
      !value.contains(equivalent) || value.strictly_contains(equivalent) ||
      !value.strictly_contains(empty) || !universe.contains(value) ||
      !value.is_disjoint_from(separate)) {
    return false;
  }
  const auto included = PPL::Poly_Con_Relation::is_included();
  const auto disjoint = PPL::Poly_Con_Relation::is_disjoint();
  const auto intersects = PPL::Poly_Con_Relation::strictly_intersects();
  const auto subsumes = PPL::Poly_Gen_Relation::subsumes();
  if (!value.relation_with(2 * x + y <= 2).implies(included) ||
      !value.relation_with(x + y > 1).implies(disjoint) ||
      !value.relation_with(4 * x + 2 * y == 3).implies(intersects) ||
      !value.relation_with((x + y %= 1) / 2).implies(included) ||
      !value.relation_with((x + y %= 0) / 2).implies(disjoint) ||
      !value.relation_with((x %= 0) / 2).implies(intersects) ||
      !value.relation_with(PPL::point(x + y, 2)).implies(subsumes) ||
      !value.relation_with(PPL::closure_point(x)).implies(subsumes) ||
      value.relation_with(PPL::ray(x - y)).implies(subsumes)) {
    return false;
  }
  Shape line(2);
  line.add_constraint(x + y == 1);
  if (!line.relation_with(PPL::line(x - y)).implies(subsumes) ||
      !line.relation_with(PPL::ray(x - y)).implies(subsumes)) {
    return false;
  }
  const Shape incompatible(1);
  if (value == incompatible || !(value != incompatible)) {
    return false;
  }
  try {
    (void)value.contains(incompatible);
    return false;
  } catch (const std::invalid_argument&) {
  }
  try {
    (void)value.strictly_contains(incompatible);
    return false;
  } catch (const std::invalid_argument&) {
  }
  try {
    (void)value.is_disjoint_from(incompatible);
    return false;
  } catch (const std::invalid_argument&) {
  }
  try {
    (void)value.relation_with(PPL::Variable(2) <= 0);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.OK() && equivalent.OK() && line.OK();
}

/*! @verifies PPL-SPEC-001160
 * @verifies PPL-SPEC-001161 */
bool
extrema_witnesses_and_constants() {
  const PPL::Variable x(0), y(1);
  const Shape value = segment();
  if (!value.bounds_from_above(x) || !value.bounds_from_below(y) ||
      !extremum(value, 2 * x + y, true, 2) ||
      !extremum(value, 2 * x + y, false, 1)) {
    return false;
  }
  PPL::Coefficient n = 17, d = 19;
  bool attained = false;
  PPL::Generator witness(PPL::point(PPL::Linear_Expression(0)));
  if (!value.maximize(2 * x + y, n, d, attained, witness) || !attained ||
      observed_ratio(n, d) != 2 || !witness.is_point() ||
      witness.space_dimension() != 2 ||
      witness.coefficient(x) != witness.divisor() ||
      witness.coefficient(y) != 0) {
    return false;
  }
  if (!value.minimize(2 * x + y, n, d, attained, witness) || !attained ||
      observed_ratio(n, d) != 1 || !witness.is_point() ||
      witness.space_dimension() != 2 || witness.coefficient(x) != 0 ||
      witness.coefficient(y) != witness.divisor()) {
    return false;
  }
  Integer_Shape rectangle(2);
  rectangle.add_constraint(x >= 0);
  rectangle.add_constraint(2 * x <= 1);
  rectangle.add_constraint(y >= 0);
  rectangle.add_constraint(y <= 1);
  if (!rectangle.maximize(x + y, n, d, attained) || !attained ||
      observed_ratio(n, d) < mpq_class(3, 2) ||
      !rectangle.maximize(x + y, n, d, attained, witness) || !attained ||
      observed_ratio(n, d) != mpq_class(3, 2) || !witness.is_point() ||
      2 * witness.coefficient(x) != witness.divisor() ||
      witness.coefficient(y) != witness.divisor()) {
    return false;
  }
  Shape diagonal(2);
  diagonal.add_constraint(x + y == 1);
  PPL::Coefficient fn = 17, fd = 19, vn = 23, vd = 29;
  if (!diagonal.frequency(2 * x + 2 * y + 3, fn, fd, vn, vd) || fn != 0 ||
      fd != 1 || observed_ratio(vn, vd) != 5) {
    return false;
  }
  fn = 17;
  fd = 19;
  vn = 23;
  vd = 29;
  if (diagonal.frequency(x - y, fn, fd, vn, vd) || fn != 17 || fd != 19 ||
      vn != 23 || vd != 29) {
    return false;
  }
  const Shape empty(2, PPL::EMPTY);
  n = 17;
  d = 19;
  attained = false;
  if (empty.maximize(x, n, d, attained) || n != 17 || d != 19 || attained ||
      !empty.bounds_from_above(x) || !empty.bounds_from_below(y)) {
    return false;
  }
  try {
    (void)value.maximize(PPL::Variable(2), n, d, attained);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return rectangle.OK() && diagonal.OK();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
struct Floating_Environment {
  std::fenv_t environment;
  PPL::fpu_rounding_control_word_type rounding;
  bool valid;

  Floating_Environment() : valid(std::feholdexcept(&environment) == 0) {
    if (valid) {
      rounding =
        PPL::fpu_save_rounding_direction(PPL::round_fpu_dir(PPL::ROUND_UP));
    }
  }

  ~Floating_Environment() {
    if (valid) {
      PPL::fpu_restore_rounding_direction(rounding);
      std::fesetenv(&environment);
    }
  }
};

template <class T>
bool
native_exact_type() {
  const PPL::Variable x(0), y(1);
  PPL::Octagonal_Shape<T> half(2);
  half.add_constraint(2 * x == 1);
  half.add_constraint(y == 0);
  PPL::Coefficient fn, fd, vn, vd;
  return !half.is_empty() && half.affine_dimension() == 0 &&
         half.is_discrete() && !half.contains_integer_point() &&
         half.relation_with(PPL::point(x, 2))
           .implies(PPL::Poly_Gen_Relation::subsumes()) &&
         half.frequency(x, fn, fd, vn, vd) && fn == 0 && fd == 1 &&
         observed_ratio(vn, vd) == mpq_class(1, 2) &&
         extremum(half, x, true, mpq_class(1, 2)) && half.OK();
}
#endif
/*! @verifies PPL-SPEC-001146
 * @verifies PPL-SPEC-001153
 * @verifies PPL-SPEC-001155
 * @verifies PPL-SPEC-001159
 * @verifies PPL-SPEC-001160
 * @verifies PPL-SPEC-001161 */
bool
native_runtime() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Floating_Environment environment;
  if (!environment.valid) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!native_exact_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_exact_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_exact_type<long double>()) {
    return false;
  }
#endif
  return PPL::fpu_get_rounding_direction() ==
         PPL::round_fpu_dir(PPL::ROUND_UP);
#else
  return true;
#endif
}
} // namespace

int
main() {
  Initialization initialization;
  bool result = false;
  try {
    result = real_carrier_and_dimensions() && owned_values_and_exchange() &&
             outward_coefficient_conversion() && descriptor_construction() &&
             owned_exact_exports() && classifications_and_relations() &&
             extrema_witnesses_and_constants() && native_runtime();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
  }
  if (!result) {
    std::cerr << "Installed octagonal foundation interfaces failed.\n";
  }
  return result ? 0 : 1;
}
