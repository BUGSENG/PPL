/* Installed Box construction from numerical-domain descriptions.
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
#define PPL_BOX_CONVERSIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
using namespace Parma_Polyhedra_Library;

namespace {

const Complexity_Class complexities[] = {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY,
                                         POLYNOMIAL_COMPLEXITY};

bool
bounds(const Rational_Box& box, dimension_type i, const mpq_class& lower,
       const mpq_class& upper, bool lower_open = false,
       bool upper_open = false) {
  if (!box.OK() || box.is_empty() || i >= box.space_dimension()) {
    return false;
  }
  const Rational_Interval& factor = box.get_interval(Variable(i));
  return !factor.lower_is_boundary_infinity() &&
         !factor.upper_is_boundary_infinity() && factor.lower() == lower &&
         factor.upper() == upper && factor.lower_is_open() == lower_open &&
         factor.upper_is_open() == upper_open;
}

/*! @verifies PPL-SPEC-001044 Uses both const-source constructors for
 * fractional strict coordinate constraints. */
bool
coordinate_constraints() {
  const Variable x(0), y(1);
  Constraint_System source;
  source.insert(3 * x > 1);
  source.insert(2 * x <= 5);
  source.insert(y == 2);
  const Rational_Box ordinary(source), recycled(source, Recycle_Input());
  return ordinary.space_dimension() == 2 && recycled == ordinary &&
         bounds(ordinary, 0, mpq_class(1, 3), mpq_class(5, 2), true) &&
         bounds(ordinary, 1, 2, 2) && source.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001045 Uses both const-source constructors for rational
 * coordinate equalities. */
bool
coordinate_congruences() {
  const Variable x(0), y(1);
  Congruence_System source;
  source.insert((2 * x %= 1) / 0);
  source.insert((3 * y %= -2) / 0);
  const Rational_Box ordinary(source), recycled(source, Recycle_Input());
  return ordinary.space_dimension() == 2 && recycled == ordinary &&
         bounds(ordinary, 0, mpq_class(1, 2), mpq_class(1, 2)) &&
         bounds(ordinary, 1, mpq_class(-2, 3), mpq_class(-2, 3)) &&
         source.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001046 Checks excluded generator extrema and a
 * one-sided ray through both overloads. */
bool
polyhedral_generators() {
  const Variable x(0), y(1);
  Generator_System source;
  source.insert(point(x));
  source.insert(closure_point(Linear_Expression(0)));
  source.insert(closure_point(2 * x));
  source.insert(ray(y));
  const Rational_Box ordinary(source), recycled(source, Recycle_Input());
  if (ordinary.space_dimension() != 2 || recycled != ordinary ||
      !bounds(ordinary, 0, 0, 2, true, true)) {
    return false;
  }
  const Rational_Interval& factor = ordinary.get_interval(y);
  return !factor.lower_is_boundary_infinity() && factor.lower() == 0 &&
         !factor.lower_is_open() && factor.upper_is_boundary_infinity() &&
         source.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001047 Checks an implied unary difference bound under
 * every complexity choice. */
bool
bounded_difference_shape() {
  const Variable x(0), y(1);
  BD_Shape<mpq_class> source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(x - y <= 2);
  source.add_constraint(y >= -1);
  source.add_constraint(y <= 3);
  for (Complexity_Class complexity : complexities) {
    const Rational_Box result(source, complexity);
    if (result.space_dimension() != 2 || !bounds(result, 0, 0, 5) ||
        !bounds(result, 1, -1, 3)) {
      return false;
    }
  }
  return source.space_dimension() == 2 && !source.is_empty();
}

/*! @verifies PPL-SPEC-001048 Checks a half-integral implied octagonal bound
 * under every complexity choice. */
bool
octagonal_shape() {
  const Variable x(0), y(1);
  Octagonal_Shape<mpq_class> source(2);
  source.add_constraint(x >= 0);
  source.add_constraint(y >= 0);
  source.add_constraint(x + y <= 4);
  source.add_constraint(x - y <= 1);
  for (Complexity_Class complexity : complexities) {
    const Rational_Box result(source, complexity);
    if (result.space_dimension() != 2 ||
        !bounds(result, 0, 0, mpq_class(5, 2)) || !bounds(result, 1, 0, 4)) {
      return false;
    }
  }
  return source.space_dimension() == 2 && !source.is_empty();
}

/*! @verifies PPL-SPEC-001049 Checks exact open ANY bounds and conservative
 * complexity-sensitive polyhedron conversions. */
bool
polyhedra() {
  const Variable x(0), y(1);
  NNC_Polyhedron source(2);
  source.add_constraint(x > 0);
  source.add_constraint(x < 2);
  source.add_constraint(y == 1);
  const Rational_Box exact(source);
  if (exact.space_dimension() != 2 || !bounds(exact, 0, 0, 2, true, true) ||
      !bounds(exact, 1, 1, 1)) {
    return false;
  }
  for (Complexity_Class complexity : complexities) {
    const Rational_Box result(source, complexity);
    if (!result.OK() || result.space_dimension() != 2 ||
        !result.contains(exact) || !bounds(result, 1, 1, 1)) {
      return false;
    }
  }
  return source.space_dimension() == 2 && !source.is_empty();
}

/*! @verifies PPL-SPEC-001050 Checks a fixed fractional coordinate and an
 * unbounded periodic coordinate. */
bool
grids() {
  const Variable x(0), y(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(x + 2 * y, 2));
  source.add_grid_generator(parameter(2 * y));
  for (Complexity_Class complexity : complexities) {
    const Rational_Box result(source, complexity);
    if (result.space_dimension() != 2 ||
        !bounds(result, 0, mpq_class(1, 2), mpq_class(1, 2)) ||
        !result.get_interval(y).is_universe()) {
      return false;
    }
  }
  return source.space_dimension() == 2 && !source.is_empty();
}

/*! @verifies PPL-SPEC-001051 Checks component-box intersection without
 * imposing global bestness on periodic products. */
bool
products() {
  const Variable x(0), y(1);
  using Product = Domain_Product<C_Polyhedron, Grid>::Direct_Product;
  Product source(2);
  source.refine_with_constraint(x >= 0);
  source.refine_with_constraint(x <= 4);
  source.refine_with_constraint(y >= -2);
  source.refine_with_constraint(y <= 3);
  source.refine_with_congruence((x %= 1) / 3);
  for (Complexity_Class complexity : complexities) {
    const Rational_Box result(source, complexity);
    if (result.space_dimension() != 2 || !bounds(result, 0, 0, 4) ||
        !bounds(result, 1, -2, 3)) {
      return false;
    }
  }
  return source.space_dimension() == 2 && !source.is_empty();
}
} // namespace

int
main() {
#ifdef PPL_BOX_CONVERSIONS_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result = coordinate_constraints() && coordinate_congruences() &&
                      polyhedral_generators() && bounded_difference_shape() &&
                      octagonal_shape() && polyhedra() && grids() &&
                      products();
#ifdef PPL_BOX_CONVERSIONS_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr << "Installed Box construction interfaces failed.\n";
  }
  return result ? 0 : 1;
}
