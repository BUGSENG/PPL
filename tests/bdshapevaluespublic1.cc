/* Installed bounded-difference values and foundational queries.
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
#define PPL_BD_VALUES_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;
using Integer_Shape = BD_Shape<mpz_class>;
const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

bool
extremum(const Shape& shape, const Linear_Expression& expression, bool upper,
         const mpq_class& expected) {
  Coefficient numerator = 17, denominator = 19;
  bool attained = false;
  const bool finite =
    upper ? shape.maximize(expression, numerator, denominator, attained)
          : shape.minimize(expression, numerator, denominator, attained);
  mpq_class actual;
  assign_r(actual.get_num(), numerator, ROUND_NOT_NEEDED);
  assign_r(actual.get_den(), denominator, ROUND_NOT_NEEDED);
  return finite && attained && denominator > 0 &&
         actual == expected;
}

/*! @verifies PPL-SPEC-001056
    @verifies PPL-SPEC-001057
    @verifies PPL-SPEC-001063
    @verifies PPL-SPEC-001065 */
bool
carrier_and_dimensions() {
  static_assert(std::is_same<Shape::coefficient_type_base, mpq_class>::value);
  const Variable x(0), y(1);
  const Shape zero, zero_empty(0, EMPTY), universe(2), empty(2, EMPTY);
  if (!zero.is_universe() || zero.is_empty() || !zero.is_bounded() ||
      !zero.is_discrete() || !zero.contains_integer_point() ||
      zero.affine_dimension() != 0 || !zero_empty.is_empty() ||
      zero_empty.contains_integer_point() || !empty.is_bounded() ||
      !empty.is_discrete() || empty.affine_dimension() != 0 ||
      universe.space_dimension() != 2 || universe.affine_dimension() != 2 ||
      universe.is_bounded() || universe.is_discrete() ||
      universe.constrains(x) || !empty.constrains(y)) {
    return false;
  }
  Integer_Shape real_carrier(2);
  real_carrier.add_constraint(x >= 0);
  real_carrier.add_constraint(x <= 1);
  if (!real_carrier.is_topologically_closed() ||
      !real_carrier.relation_with(point(x, 2))
         .implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  try {
    (void)universe.constrains(Variable(2));
    return false;
  } catch (const std::invalid_argument&) {
  }
  return true;
}

/*! @verifies PPL-SPEC-001058
    @verifies PPL-SPEC-001060 */
bool
owned_values() {
  const Variable x(0);
  Shape source(1);
  source.add_constraint(x >= -1);
  source.add_constraint(x <= 3);
  for (Complexity_Class complexity : complexities) {
    Shape copy(source, complexity);
    Shape assigned(3, EMPTY);
    if (&(assigned = copy) != &assigned || assigned.space_dimension() != 1 ||
        !extremum(assigned, x, true, 3) ||
        !extremum(assigned, x, false, -1)) {
      return false;
    }
    Shape& alias = assigned;
    assigned = alias;
    assigned.add_constraint(x <= 2);
    if (!extremum(copy, x, true, 3) || !extremum(source, x, true, 3)) {
      return false;
    }
    Shape empty(2, EMPTY);
    assigned.m_swap(empty);
    if (assigned.space_dimension() != 2 || !assigned.is_empty() ||
        empty.space_dimension() != 1 || !extremum(empty, x, true, 2)) {
      return false;
    }
    swap(assigned, empty);
    assigned.m_swap(assigned);
    if (empty.space_dimension() != 2 || !empty.is_empty() ||
        !extremum(assigned, x, true, 2)) {
      return false;
    }
  }
  Shape survivor;
  {
    Shape temporary(source);
    survivor = temporary;
  }
  return extremum(survivor, x, false, -1) && extremum(survivor, x, true, 3);
}

/*! @verifies PPL-SPEC-001059 */
bool
outward_profiles() {
  const Variable x(0);
  Shape rational(1);
  rational.add_constraint(3 * x >= 1);
  rational.add_constraint(3 * x <= 5);
  for (Complexity_Class complexity : complexities) {
    const Integer_Shape rounded(rational, complexity);
    const Shape restored(rounded, complexity);
    if (!restored.contains(rational) || !extremum(restored, x, false, 0) ||
        !extremum(restored, x, true, 2) ||
        !extremum(rational, x, false, mpq_class(1, 3)) ||
        !extremum(rational, x, true, mpq_class(5, 3))) {
      return false;
    }
    const Shape empty(Integer_Shape(2, EMPTY), complexity);
    if (!empty.is_empty() || empty.space_dimension() != 2) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001061
    @verifies PPL-SPEC-001062 */
bool
descriptor_construction() {
  const Variable x(0), y(1);
  Constraint_System constraints;
  constraints.insert(x - y == 2);
  constraints.insert(2 * x <= 5);
  constraints.insert(y >= -1);
  const Shape from_constraints(constraints);
  if (!extremum(from_constraints, x - y, true, 2) ||
      !extremum(from_constraints, x, true, mpq_class(5, 2)) ||
      !extremum(from_constraints, y, false, -1) ||
      Shape::can_recycle_constraint_systems() ||
      Shape::can_recycle_congruence_systems()) {
    return false;
  }
  Congruence_System congruences;
  congruences.insert((2 * x - 2 * y %= 1) / 0);
  congruences.insert((3 * y %= -2) / 0);
  const Shape from_congruences(congruences);
  if (!extremum(from_congruences, x, true, mpq_class(-1, 6)) ||
      !extremum(from_congruences, y, false, mpq_class(-2, 3))) {
    return false;
  }
  Constraint_System unsupported(constraints);
  unsupported.insert(x + y <= 7);
  try {
    const Shape rejected(unsupported);
    return false;
  } catch (const std::invalid_argument&) {
  }
  Congruence_System periodic;
  periodic.insert((x %= 1) / 2);
  try {
    const Shape rejected(periodic);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return constraints.space_dimension() == 2 &&
         congruences.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001064 */
bool
owned_exports() {
  const Variable x(0), y(1);
  Constraint_System constraints, minimal;
  Congruence_System affine, affine_minimal;
  {
    Shape source(2);
    source.add_constraint(x - y == 1);
    source.add_constraint(y >= 0);
    source.add_constraint(y <= 2);
    constraints = source.constraints();
    minimal = source.minimized_constraints();
    affine = source.congruences();
    affine_minimal = source.minimized_congruences();
    source = Shape(0, EMPTY);
  }
  const Shape restored(constraints), irredundant(minimal);
  const Shape hull(affine), minimal_hull(affine_minimal);
  return restored.space_dimension() == 2 && restored == irredundant &&
         extremum(restored, x, false, 1) && extremum(restored, x, true, 3) &&
         extremum(restored, y, false, 0) && extremum(restored, y, true, 2) &&
         hull == minimal_hull && hull.affine_dimension() == 1 &&
         extremum(hull, x - y, true, 1) && !hull.bounds_from_above(y);
}

/*! @verifies PPL-SPEC-001065
    @verifies PPL-SPEC-001066
    @verifies PPL-SPEC-001067
    @verifies PPL-SPEC-001068
    @verifies PPL-SPEC-001069 */
bool
classifications_and_relations() {
  const Variable x(0), y(1);
  Shape shape(2);
  shape.add_constraint(x >= 0);
  shape.add_constraint(x <= 2);
  shape.add_constraint(y == 1);
  Shape equivalent(shape);
  equivalent.add_constraint(x - y <= 1);
  const Shape empty(2, EMPTY), universe(2);
  Shape disjoint(2);
  disjoint.add_constraint(x >= 3);
  if (!shape.is_bounded() || shape.is_discrete() ||
      !shape.contains_integer_point() || !shape.constrains(x) ||
      !shape.constrains(y) || shape.affine_dimension() != 1 ||
      !(shape == equivalent) || shape != equivalent ||
      shape.hash_code() != equivalent.hash_code() ||
      !shape.contains(equivalent) || shape.strictly_contains(equivalent) ||
      !shape.strictly_contains(empty) || !universe.contains(shape) ||
      !shape.is_disjoint_from(disjoint)) {
    return false;
  }
  if (!shape.relation_with(x + y <= 3)
         .implies(Poly_Con_Relation::is_included()) ||
      !shape.relation_with(x + y >= 4)
         .implies(Poly_Con_Relation::is_disjoint()) ||
      !shape.relation_with(x + y == 2)
         .implies(Poly_Con_Relation::strictly_intersects()) ||
      !shape.relation_with((y %= 1) / 2)
         .implies(Poly_Con_Relation::is_included()) ||
      !shape.relation_with((x %= 1) / 2)
         .implies(Poly_Con_Relation::strictly_intersects()) ||
      !shape.relation_with(point(x + 2 * y, 2))
         .implies(Poly_Gen_Relation::subsumes()) ||
      !shape.relation_with(closure_point(y))
         .implies(Poly_Gen_Relation::subsumes()) ||
      shape.relation_with(ray(x)).implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  const Shape wrong_dimension(1);
  try {
    (void)shape.contains(wrong_dimension);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return shape.OK() && equivalent.OK();
}

/*! @verifies PPL-SPEC-001070
    @verifies PPL-SPEC-001071 */
bool
extrema_and_frequency() {
  const Variable x(0), y(1);
  Shape shape(2);
  shape.add_constraint(x >= 0);
  shape.add_constraint(y >= 0);
  shape.add_constraint(x - y <= 1);
  shape.add_constraint(y <= 2);
  Coefficient n = 17, d = 19;
  bool attained = false;
  Generator witness(point(Linear_Expression(0)));
  if (!shape.bounds_from_above(x + y) || !shape.bounds_from_below(x + y) ||
      !shape.maximize(x + y, n, d, attained, witness) || n != 5 || d != 1 ||
      !attained || !witness.is_point() ||
      witness.coefficient(x) != 3 * witness.divisor() ||
      witness.coefficient(y) != 2 * witness.divisor() ||
      !shape.minimize(x + y, n, d, attained, witness) || n != 0 || d != 1 ||
      !attained || !witness.is_point() || witness.coefficient(x) != 0 ||
      witness.coefficient(y) != 0 || !extremum(shape, x + y, true, 5) ||
      !extremum(shape, x + y, false, 0)) {
    return false;
  }
  Shape line(2);
  line.add_constraint(x - y == 1);
  Coefficient fn = 17, fd = 19, vn = 23, vd = 29;
  if (!line.frequency(2 * x - 2 * y + 3, fn, fd, vn, vd) || fn != 0 ||
      fd != 1 || vn != 5 || vd != 1) {
    return false;
  }
  fn = 17;
  fd = 19;
  vn = 23;
  vd = 29;
  if (line.frequency(x, fn, fd, vn, vd) || fn != 17 || fd != 19 || vn != 23 ||
      vd != 29) {
    return false;
  }
  const Shape empty(2, EMPTY);
  n = 17;
  d = 19;
  attained = false;
  if (empty.maximize(x, n, d, attained) || n != 17 || d != 19 || attained ||
      !empty.bounds_from_above(x) || !empty.bounds_from_below(x)) {
    return false;
  }
  return shape.OK() && line.OK();
}
} // namespace

int
main() {
#ifdef PPL_BD_VALUES_MANUAL_INITIALIZATION
  initialize();
#endif
  bool ok = true;
  try {
    ok = carrier_and_dimensions() && owned_values() && outward_profiles() &&
         descriptor_construction() && owned_exports() &&
         classifications_and_relations() && extrema_and_frequency();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    ok = false;
  }
#ifdef PPL_BD_VALUES_MANUAL_INITIALIZATION
  finalize();
#endif
  return ok ? 0 : 1;
}
