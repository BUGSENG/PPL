/* Installed bounded-difference coordinate transformation interfaces.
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
#define PPL_BD_COORDINATES_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;

bool
bound(const Shape& shape, const Linear_Expression& expression, bool upper,
      const mpq_class& expected) {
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

Shape
interval(int lower, int upper) {
  const Variable x(0);
  Generator_System points;
  points.insert(point(lower * x));
  points.insert(point(upper * x));
  return Shape(points);
}

Shape
coupled() {
  const Variable x(0), y(1), z(2);
  Generator_System points;
  points.insert(point(3 * x + 2 * y));
  points.insert(point(4 * x + 3 * y + z));
  return Shape(points);
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001103 */
bool
free_and_zero_extension() {
  const Variable x(0), y(1), z(2);
  Shape free = interval(1, 2), zero(free);
  free.add_space_dimensions_and_embed(2);
  zero.add_space_dimensions_and_project(2);
  return free.space_dimension() == 3 && zero.space_dimension() == 3 &&
         free.OK() && zero.OK() && bound(free, x, false, 1) &&
         bound(free, x, true, 2) && !free.bounds_from_above(y) &&
         !free.bounds_from_below(y) && !free.bounds_from_above(z) &&
         !free.bounds_from_below(z) && bound(zero, y, false, 0) &&
         bound(zero, y, true, 0) && bound(zero, z, false, 0) &&
         bound(zero, z, true, 0) && bound(zero, x - y, false, 1) &&
         bound(zero, x - y, true, 2);
}

/*! @verifies PPL-SPEC-001104 */
bool
cartesian_concatenation() {
  const Variable x(0), y(1);
  Shape left = interval(1, 2);
  const Shape right = interval(-3, -1);
  left.concatenate_assign(right);
  return left.space_dimension() == 2 && right.space_dimension() == 1 &&
         left.OK() && bound(left, x, false, 1) && bound(left, x, true, 2) &&
         bound(left, y, false, -3) && bound(left, y, true, -1) &&
         bound(left, x - y, false, 2) && bound(left, x - y, true, 5) &&
         bound(right, x, false, -3) && bound(right, x, true, -1);
}

/*! @verifies PPL-SPEC-001105 */
bool
existential_removal() {
  const Variable x(0), y(1);
  Shape value = coupled();
  Variables_Set selected;
  selected.insert(y);
  value.remove_space_dimensions(selected);
  if (value.space_dimension() != 2 || !value.OK() ||
      !bound(value, x - y, false, 3) || !bound(value, x - y, true, 3) ||
      !bound(value, y, false, 0) || !bound(value, y, true, 1)) {
    return false;
  }
  value.remove_higher_space_dimensions(1);
  return value.space_dimension() == 1 && value.OK() &&
         bound(value, x, false, 3) && bound(value, x, true, 4);
}

/*! @verifies PPL-SPEC-001106 */
bool
partial_permutation() {
  const Variable x(0), y(1);
  Shape value = coupled();
  Partial_Function mapping;
  mapping.insert(0, 1);
  mapping.insert(2, 0);
  value.map_space_dimensions(mapping);
  return value.space_dimension() == 2 && value.OK() &&
         bound(value, x, false, 0) && bound(value, x, true, 1) &&
         bound(value, y, false, 3) && bound(value, y, true, 4) &&
         bound(value, y - x, false, 3) && bound(value, y - x, true, 3);
}

/*! @verifies PPL-SPEC-001107 */
bool
independent_fiber_expansion() {
  const Variable x(0), y(1), z(2), w(3);
  Shape value(2);
  value.add_constraint(y >= 0);
  value.add_constraint(y <= 1);
  value.add_constraint(x - y >= 1);
  value.add_constraint(x - y <= 2);
  value.expand_space_dimension(x, 2);
  return value.space_dimension() == 4 && value.OK() &&
         bound(value, z - y, false, 1) && bound(value, z - y, true, 2) &&
         bound(value, w - y, false, 1) && bound(value, w - y, true, 2) &&
         bound(value, z - w, false, -1) && bound(value, z - w, true, 1) &&
         value.relation_with(point(x + 2 * z + w))
           .implies(Poly_Gen_Relation::subsumes());
}

/*! @verifies PPL-SPEC-001108 */
bool
alternative_coordinate_folding() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x >= 1);
  value.add_constraint(x <= 2);
  value.add_constraint(y >= 4);
  value.add_constraint(y <= 5);
  value.add_constraint(z >= -1);
  value.add_constraint(z <= 0);
  Variables_Set selected;
  selected.insert(y);
  value.fold_space_dimensions(selected, x);
  return value.space_dimension() == 2 && value.OK() &&
         bound(value, x, false, 1) && bound(value, x, true, 5) &&
         bound(value, y, false, -1) && bound(value, y, true, 0) &&
         bound(value, x - y, false, 1) && bound(value, x - y, true, 6);
}
} // namespace

int
main() {
#ifdef PPL_BD_COORDINATES_MANUAL_INITIALIZATION
  initialize();
#endif
  bool ok;
  try {
    ok = free_and_zero_extension() && cartesian_concatenation() &&
         existential_removal() && partial_permutation() &&
         independent_fiber_expansion() && alternative_coordinate_folding();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    ok = false;
  }
#ifdef PPL_BD_COORDINATES_MANUAL_INITIALIZATION
  finalize();
#endif
  return ok ? 0 : 1;
}
