/* Test powerset construction from numerical products with box destinations.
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

#include "ppl_test.hh"

namespace {

/* @verifies PPL-SPEC-001397 */
template <typename First, typename Second>
using Product = typename Domain_Product<First, Second>::Direct_Product;
/* @verifies PPL-SPEC-001397 */
using Poly_Grid_Product = Product<C_Polyhedron, Grid>;
/* @verifies PPL-SPEC-001397 */
using Grid_Product = Product<Grid, Grid>;
/* @verifies PPL-SPEC-001397 */
using Boxes = Pointset_Powerset<Rational_Box>;

/* @verifies PPL-SPEC-001397 */
C_Polyhedron
literal_point() {
  const Variable A(0), B(1);
  return C_Polyhedron(Generator_System(point(5 * A - 6 * B, 15)));
}

/* @verifies PPL-SPEC-001397 */
C_Polyhedron
literal_cylinder() {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(5 * A - 6 * C, 15));
  generators.insert(line(B));
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001397 */
Congruence_System
cylinder_equalities() {
  const Variable A(0), C(2);
  Congruence_System constraints;
  constraints.insert((3 * A %= 1) / 0);
  constraints.insert((5 * C %= -2) / 0);
  return constraints;
}

/* @verifies PPL-SPEC-001397 */
bool
matches(const Boxes& boxes, const C_Polyhedron& literal) {
  const Boxes expected(literal);
  return boxes.space_dimension() == literal.space_dimension() &&
         boxes.geometrically_equals(expected) && boxes.OK();
}

/*!
  \brief Check const congruence products construct exact rational singleton
  powersets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
const_congruence_products_construct_exact_rational_singleton_powersets() {
  const Variable A(0), B(1);
  Congruence_System equations;
  equations.insert((3 * A %= 1) / 0);
  equations.insert((5 * B %= -2) / 0);
  const Congruence_System frozen(equations);
  const Poly_Grid_Product product(frozen);
  const C_Polyhedron literal = literal_point();
  const Boxes actual(product);
  return matches(actual, literal) && actual.size() == 1 &&
         product.domain1() == literal && product.domain2() == Grid(literal) &&
         Grid(frozen) == Grid(literal) && product.OK();
}

/*!
  \brief Check bounded complexity conversion preserves coordinate aligned
  cylinders.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
bounded_complexity_conversion_preserves_coordinate_aligned_cylinders() {
  const Congruence_System equations = cylinder_equalities();
  const Poly_Grid_Product product(equations);
  // Each component already fixes A and C and leaves B free; its exact box
  // is the same cylinder, without any relational optimization requirement.
  const Boxes actual(product, POLYNOMIAL_COMPLEXITY);
  const C_Polyhedron literal = literal_cylinder();
  return matches(actual, literal) && actual.size() == 1 &&
         product.domain1() == literal && product.domain2() == Grid(literal) &&
         product.OK();
}

/*!
  \brief Check contradictory const systems preserve bottom in both
  constructor paths.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
contradictory_const_systems_preserve_bottom_in_both_constructor_paths() {
  const Variable A(0);
  Congruence_System equations;
  equations.insert((A %= 0) / 0);
  equations.insert((A %= 1) / 0);
  equations.set_space_dimension(3);
  const Congruence_System frozen(equations);
  const Poly_Grid_Product product(frozen);
  const Boxes eager(product, ANY_COMPLEXITY);
  const Boxes bounded(product, POLYNOMIAL_COMPLEXITY);
  return eager.is_empty() && bounded.is_empty() &&
         eager.space_dimension() == 3 && bounded.space_dimension() == 3 &&
         eager.OK() && bounded.OK() && product.is_empty() && product.OK();
}

/*!
  \brief Check degenerate products retain scalar and positive dimension
  identities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
degenerate_products_retain_scalar_and_positive_dimension_identities() {
  for (dimension_type dimension : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Poly_Grid_Product product(dimension, kind);
      const Boxes expected(dimension, kind);
      for (Complexity_Class complexity :
           {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
        const Boxes actual(product, complexity);
        if (actual.space_dimension() != dimension ||
            !actual.geometrically_equals(expected) || !actual.OK() ||
            actual.is_empty() != (kind == EMPTY) ||
            actual.is_universe() != (kind == UNIVERSE)) {
          return false;
        }
      }
      if (!product.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check converted powersets own independent component and disjunct
  histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
converted_powersets_own_independent_component_and_disjunct_histories() {
  const Variable A(0), B(1), C(2);
  const Congruence_System equations = cylinder_equalities();
  Poly_Grid_Product source(equations);
  if (source.is_empty()) {
    return false;
  }
  Boxes converted(source);
  const Boxes retained(converted);
  source.refine_with_constraint(A == 2);
  converted.unconstrain(Variables_Set(A));
  Generator_System generators;
  generators.insert(point(-2 * C, 5));
  generators.insert(line(A));
  generators.insert(line(B));
  return source.is_empty() && source.OK() &&
         matches(converted, C_Polyhedron(generators)) &&
         matches(retained, literal_cylinder());
}

/*!
  \brief Check proper rational cosets convert to their exact box hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001397
*/
bool
proper_rational_cosets_convert_to_their_exact_box_hull() {
  const Variable A(0), B(1);
  Congruence_System equations;
  equations.insert((2 * A %= 1) / 4);
  equations.insert((2 * B %= -3) / 0);
  const Congruence_System frozen(equations);
  const Grid_Product source(frozen);
  const Boxes actual(source);
  // A=1/2+2Z has unbounded extrema in both directions; B stays -3/2.
  // A single box deliberately contains the intervening non-lattice points.
  Generator_System hull_generators;
  hull_generators.insert(point(-3 * B, 2));
  hull_generators.insert(line(A));
  Grid_Generator_System lattice_generators;
  lattice_generators.insert(grid_point(A - 3 * B, 2));
  lattice_generators.insert(parameter(2 * A));
  const Grid lattice(lattice_generators);
  return matches(actual, C_Polyhedron(hull_generators)) &&
         actual.size() == 1 && source.domain1() == lattice &&
         source.domain2() == lattice &&
         actual.relation_with(point(-3 * B, 2))
           .implies(Poly_Gen_Relation::subsumes()) &&
         !source.relation_with(point(-3 * B, 2))
            .implies(Poly_Gen_Relation::subsumes()) &&
         source.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(
  const_congruence_products_construct_exact_rational_singleton_powersets);
DO_TEST(bounded_complexity_conversion_preserves_coordinate_aligned_cylinders);
DO_TEST(
  contradictory_const_systems_preserve_bottom_in_both_constructor_paths);
DO_TEST(degenerate_products_retain_scalar_and_positive_dimension_identities);
DO_TEST(converted_powersets_own_independent_component_and_disjunct_histories);
DO_TEST(proper_rational_cosets_convert_to_their_exact_box_hull);
END_MAIN
