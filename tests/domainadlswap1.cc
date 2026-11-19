/* Test ADL domain swaps and cached-state ownership.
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

/* @verifies PPL-SPEC-001060 */
using BD = BD_Shape<mpq_class>;
/* @verifies PPL-SPEC-001150 */
using Octagon = Octagonal_Shape<mpq_class>;
/* @verifies PPL-SPEC-001435 */
using Product = Domain_Product<C_Polyhedron, Grid>::Direct_Product;

/* @verifies PPL-SPEC-001060
   @verifies PPL-SPEC-001150
   @verifies PPL-SPEC-001435 */
template <typename Domain>
void
swap_by_adl(Domain& first, Domain& second) {
  using std::swap;
  swap(first, second);
}

/* @verifies PPL-SPEC-001060
   @verifies PPL-SPEC-001150
   @verifies PPL-SPEC-001435 */
C_Polyhedron
literal_point3(int a, int b, int c, int divisor) {
  const Variable A(0), B(1), C(2);
  return C_Polyhedron(
    Generator_System(point(a * A + b * B + c * C, divisor)));
}

/* @verifies PPL-SPEC-001435 */
bool
product_matches(const Product& product, const C_Polyhedron& literal) {
  return product.OK() &&
         product.space_dimension() == literal.space_dimension() &&
         product.domain1() == literal && product.domain2() == Grid(literal);
}

/*!
  \brief Check bd swap transfers cached point and empty dimensions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001060
*/
bool
bd_swap_transfers_cached_point_and_empty_dimensions() {
  const Variable A(0), B(1), C(2);
  BD first(3);
  first.add_constraint(3 * A == 1);
  first.add_constraint(B == -2);
  first.add_constraint(2 * C == 5);
  BD second(1, EMPTY);
  if (first.minimized_constraints().empty() || !second.is_empty()) {
    return false;
  }

  swap_by_adl(first, second);
  const C_Polyhedron point_before = literal_point3(2, -12, 15, 6);
  if (first.space_dimension() != 1 || !first.is_empty() ||
      second.space_dimension() != 3 || C_Polyhedron(second) != point_before) {
    return false;
  }

  // Only the transferred nonempty object gains a free B coordinate.
  second.unconstrain(B);
  second.affine_image(C, 2 * C + 1);
  Generator_System expected_generators;
  expected_generators.insert(point(A + 18 * C, 3));
  expected_generators.insert(line(B));
  const C_Polyhedron expected(expected_generators);
  first.add_space_dimensions_and_embed(1);
  swap_by_adl(second, second);
  return first.OK() && second.OK() && first.space_dimension() == 2 &&
         first.is_empty() && C_Polyhedron(second) == expected;
}

/*!
  \brief Check octagon swap keeps independent affine and projection
  histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001150
*/
bool
octagon_swap_keeps_independent_affine_and_projection_histories() {
  const Variable A(0), B(1), C(2);
  Octagon first(3);
  first.add_constraint(2 * A == 1);
  first.add_constraint(2 * B == -3);
  first.add_constraint(C == 2);
  Octagon second(1);
  second.add_constraint(A >= -2);
  second.add_constraint(4 * A <= 3);
  if (first.minimized_constraints().empty() ||
      second.minimized_constraints().empty()) {
    return false;
  }

  swap_by_adl(first, second);
  C_Polyhedron interval(1);
  interval.add_constraint(A >= -2);
  interval.add_constraint(4 * A <= 3);
  if (C_Polyhedron(first) != interval ||
      C_Polyhedron(second) != literal_point3(1, -3, 4, 2)) {
    return false;
  }

  first.affine_image(A, -2 * A + 1);
  second.remove_space_dimensions(Variables_Set(B));
  C_Polyhedron expected_interval(1);
  expected_interval.add_constraint(2 * A >= -1);
  expected_interval.add_constraint(A <= 5);
  const C_Polyhedron expected_point(Generator_System(point(A + 4 * B, 2)));
  swap_by_adl(first, first);
  return first.OK() && second.OK() &&
         C_Polyhedron(first) == expected_interval &&
         C_Polyhedron(second) == expected_point;
}

/*!
  \brief Check product swap transfers components and cached reduction state.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001435
*/
bool
product_swap_transfers_components_and_cached_reduction_state() {
  const Variable A(0), B(1);
  Product first(2);
  first.add_constraint(3 * A == 1);
  first.add_constraint(5 * B == -2);
  Product second(4);
  if (first.is_empty() || !second.is_universe()) {
    return false;
  }
  first.domain1().minimized_generators();
  first.domain2().minimized_congruences();

  swap_by_adl(first, second);
  const C_Polyhedron original_point(
    Generator_System(point(5 * A - 6 * B, 15)));
  if (!product_matches(first, C_Polyhedron(4)) ||
      !product_matches(second, original_point)) {
    return false;
  }

  first.add_constraint(2 * A - B == 1);
  second.affine_image(A, 3 * A + 1);
  second.unconstrain(B);
  C_Polyhedron cylinder(4);
  cylinder.add_constraint(2 * A - B == 1);
  C_Polyhedron line_after(2);
  line_after.add_constraint(A == 2);
  swap_by_adl(second, second);
  return product_matches(first, cylinder) &&
         product_matches(second, line_after);
}

/* @verifies PPL-SPEC-001060
   @verifies PPL-SPEC-001150
   @verifies PPL-SPEC-001435 */
template <typename Domain>
bool
swap_and_restore_dimensions(Domain& first, Domain& second) {
  const dimension_type first_dimension = first.space_dimension();
  const dimension_type second_dimension = second.space_dimension();
  swap_by_adl(first, second);
  const bool exchanged = first.space_dimension() == second_dimension &&
                         second.space_dimension() == first_dimension;
  swap_by_adl(first, first);
  swap_by_adl(second, second);
  swap_by_adl(first, second);
  return exchanged && first.space_dimension() == first_dimension &&
         second.space_dimension() == second_dimension;
}

/*!
  \brief Check large rational swaps preserve values and self swap histories.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001060
  @verifies PPL-SPEC-001150
  @verifies PPL-SPEC-001435
*/
bool
large_rational_swaps_preserve_values_and_self_swap_histories() {
  const Variable A(0), B(1), C(2);
#ifdef PPL_GMP_INTEGERS
  const Coefficient magnitude = (mpz_class(1) << 257) + 19;
#else
  // Keep the rational coordinates and swap histories within bounded storage.
  const Coefficient magnitude = 1;
#endif
  const Coefficient negative_magnitude = -magnitude;
  Constraint_System point_constraints;
  point_constraints.insert(3 * A == magnitude);
  #ifdef PPL_GMP_INTEGERS
  point_constraints.insert(5 * B == negative_magnitude);
  point_constraints.insert(7 * C == magnitude);
#else
  // Coprime denominators 3,5,7 also overflow the polyhedral oracle.
  point_constraints.insert(2 * B == negative_magnitude);
  point_constraints.insert(2 * C == magnitude);
#endif
  Constraint_System interval_constraints;
  interval_constraints.insert(A >= negative_magnitude);
  interval_constraints.insert(2 * A <= magnitude);
  const C_Polyhedron point_literal(point_constraints);
  const C_Polyhedron interval_literal(interval_constraints);
  BD bd_first(point_constraints), bd_second(interval_constraints);
  Octagon oct_first(point_constraints), oct_second(interval_constraints);
  Product product_first(point_constraints), product_second(4);
  bd_first.minimized_constraints();
  bd_second.minimized_constraints();
  oct_first.minimized_constraints();
  oct_second.minimized_constraints();
  product_first.is_empty();
  product_second.is_universe();

  const bool dimensions_exchanged =
    swap_and_restore_dimensions(bd_first, bd_second) &&
    swap_and_restore_dimensions(oct_first, oct_second) &&
    swap_and_restore_dimensions(product_first, product_second);
  return dimensions_exchanged && C_Polyhedron(bd_first) == point_literal &&
         C_Polyhedron(bd_second) == interval_literal &&
         C_Polyhedron(oct_first) == point_literal &&
         C_Polyhedron(oct_second) == interval_literal &&
         product_matches(product_first, point_literal) &&
         product_matches(product_second, C_Polyhedron(4));
}

} // namespace

BEGIN_MAIN
DO_TEST(bd_swap_transfers_cached_point_and_empty_dimensions);
DO_TEST(octagon_swap_keeps_independent_affine_and_projection_histories);
DO_TEST(product_swap_transfers_components_and_cached_reduction_state);
DO_TEST(large_rational_swaps_preserve_values_and_self_swap_histories);
END_MAIN
