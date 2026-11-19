/* Test copied and recycled bulk additions to numerical products.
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

/*!
  @verifies PPL-SPEC-001448
*/
using Box_Type = Rational_Box;
/*!
  @verifies PPL-SPEC-001448
*/
using BD_Type = BD_Shape<mpq_class>;
/* @verifies PPL-SPEC-001433 */
template <typename D1, typename D2>
using Product = typename Domain_Product<D1, D2>::Direct_Product;

/*!
  @verifies PPL-SPEC-001448
*/
C_Polyhedron
literal_point(int a, int b, int denominator) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(a * A + b * B, denominator));
  return C_Polyhedron(generators);
}

/*!
  @verifies PPL-SPEC-001448
*/
C_Polyhedron
literal_segment(int a0, int b0, int a1, int b1) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(a0 * A + b0 * B));
  generators.insert(point(a1 * A + b1 * B));
  return C_Polyhedron(generators);
}

/*!
  @verifies PPL-SPEC-001448
*/
C_Polyhedron
literal_rectangle(int low_a, int high_a, int low_b, int high_b) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(low_a * A + low_b * B));
  generators.insert(point(low_a * A + high_b * B));
  generators.insert(point(high_a * A + low_b * B));
  generators.insert(point(high_a * A + high_b * B));
  return C_Polyhedron(generators);
}

/*!
  @verifies PPL-SPEC-001448
*/
template <typename D1, typename D2, typename Reduction>
bool
both_components_match(
  const Partially_Reduced_Product<D1, D2, Reduction>& product,
  const C_Polyhedron& literal) {
  const D1 first(literal);
  const D2 second(literal);
  return product.OK() && product.space_dimension() == 2 &&
         product.domain1() == first && product.domain2() == second;
}

/*!
  @verifies PPL-SPEC-001448
*/
template <typename P>
bool
contains_literal_point(const P& product, int a, int b, int denominator = 1) {
  const Variable A(0), B(1);
  return product.relation_with(point(a * A + b * B, denominator))
    .implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
copied_constraint_batches_determine_a_rational_singleton() {
  const Variable A(0), B(1);
  Constraint_System constraints;
  constraints.insert(3 * A == 1);
  constraints.insert(2 * A - B == 0);
  Product<C_Polyhedron, Grid> first(2);
  Product<Grid, C_Polyhedron> second(2);
  if (!first.is_universe() || !second.is_universe()) {
    return false;
  }
  first.add_constraints(constraints);
  // The copy-taking operation leaves the same input usable in the other
  // order.
  second.add_constraints(constraints);
  const C_Polyhedron expected = literal_point(1, 2, 3);
  return both_components_match(first, expected) &&
         both_components_match(second, expected) &&
         contains_literal_point(first, 1, 2, 3) &&
         !contains_literal_point(first, 1, 2, 1);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
copied_congruence_equalities_determine_a_rational_singleton() {
  const Variable A(0), B(1);
  Congruence_System congruences;
  congruences.insert(5 * A == -2);
  congruences.insert(10 * B == 7);
  Product<C_Polyhedron, Grid> first(2);
  Product<Grid, C_Polyhedron> second(2);
  if (!first.is_universe() || !second.is_universe()) {
    return false;
  }
  first.add_congruences(congruences);
  second.add_congruences(congruences);
  const C_Polyhedron expected = literal_point(-4, 7, 10);
  return both_components_match(first, expected) &&
         both_components_match(second, expected) &&
         contains_literal_point(second, -4, 7, 10) &&
         !contains_literal_point(second, -4, 6, 10);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
first_constraint_recycler_receives_a_closed_segment() {
  const Variable A(0), B(1);
  Product<C_Polyhedron, Box_Type> product(2);
  if (!product.is_universe()) {
    return false;
  }
  {
    Constraint_System donor;
    donor.insert(A >= -1);
    donor.insert(A <= 2);
    donor.insert(B == 3);
    product.add_recycled_constraints(donor);
    // The recycling contract only promises that the donor can be destroyed.
  }
  const C_Polyhedron expected = literal_segment(-1, 3, 2, 3);
  return both_components_match(product, expected) &&
         contains_literal_point(product, 1, 3) &&
         !contains_literal_point(product, 3, 3);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
second_constraint_recycler_receives_an_unbounded_ray() {
  const Variable A(0), B(1);
  Product<Box_Type, C_Polyhedron> product(2);
  if (!product.is_universe()) {
    return false;
  }
  {
    Constraint_System donor;
    donor.insert(A == -2);
    donor.insert(B >= 1);
    product.add_recycled_constraints(donor);
  }
  Generator_System generators;
  generators.insert(point(-2 * A + B));
  generators.insert(ray(B));
  const C_Polyhedron expected(generators);
  return both_components_match(product, expected) &&
         contains_literal_point(product, -2, 100) &&
         !contains_literal_point(product, -2, 0) &&
         !contains_literal_point(product, -1, 100);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
nonrecycling_constraint_components_receive_the_same_rectangle() {
  const Variable A(0), B(1);
  Product<Box_Type, BD_Type> product(2);
  if (!product.is_universe()) {
    return false;
  }
  {
    Constraint_System donor;
    donor.insert(A >= -2);
    donor.insert(A <= 3);
    donor.insert(B >= 1);
    donor.insert(B <= 4);
    product.add_recycled_constraints(donor);
  }
  const C_Polyhedron expected = literal_rectangle(-2, 3, 1, 4);
  return both_components_match(product, expected) &&
         contains_literal_point(product, 1, 2) &&
         !contains_literal_point(product, 4, 2);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
first_congruence_recycler_preserves_a_bounded_odd_lattice() {
  const Variable A(0), B(1);
  Product<Grid, C_Polyhedron> product(2);
  Constraint_System bounds;
  bounds.insert(A >= -2);
  bounds.insert(A <= 3);
  bounds.insert(B == 1);
  product.refine_with_constraints(bounds);
  if (product.is_empty()) {
    return false;
  }
  {
    Congruence_System donor;
    donor.insert((A %= 1) / 2);
    product.add_recycled_congruences(donor);
  }
  Grid_Generator_System lattice;
  lattice.insert(grid_point(-A + B));
  lattice.insert(parameter(2 * A));
  const Grid expected_lattice(lattice);
  const C_Polyhedron expected_segment = literal_segment(-2, 1, 3, 1);
  if (!product.OK() || product.domain1() != expected_lattice ||
      product.domain2() != expected_segment) {
    return false;
  }
  for (int a = -3; a <= 4; ++a) {
    const bool expected = a == -1 || a == 1 || a == 3;
    if (contains_literal_point(product, a, 1) != expected) {
      return false;
    }
  }
  return !contains_literal_point(product, 1, 2, 2);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
second_congruence_recycler_preserves_two_independent_residues() {
  const Variable A(0), B(1);
  Product<C_Polyhedron, Grid> product(2);
  Constraint_System bounds;
  bounds.insert(A >= -1);
  bounds.insert(A <= 7);
  bounds.insert(B >= 0);
  bounds.insert(B <= 6);
  product.refine_with_constraints(bounds);
  if (product.is_empty()) {
    return false;
  }
  {
    Congruence_System donor;
    donor.insert((A %= 0) / 3);
    donor.insert((B %= 2) / 4);
    product.add_recycled_congruences(donor);
  }
  Grid_Generator_System lattice;
  lattice.insert(grid_point(2 * B));
  lattice.insert(parameter(3 * A));
  lattice.insert(parameter(4 * B));
  const Grid expected_lattice(lattice);
  const C_Polyhedron expected_rectangle = literal_rectangle(-1, 7, 0, 6);
  if (!product.OK() || product.domain1() != expected_rectangle ||
      product.domain2() != expected_lattice) {
    return false;
  }
  for (int a = -1; a <= 7; ++a) {
    for (int b = 0; b <= 6; ++b) {
      const bool expected =
        (a == 0 || a == 3 || a == 6) && (b == 2 || b == 6);
      if (contains_literal_point(product, a, b) != expected) {
        return false;
      }
    }
  }
  return !contains_literal_point(product, 1, 4, 2);
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
nonrecycling_congruence_components_receive_a_rational_point() {
  const Variable A(0), B(1);
  Product<Box_Type, BD_Type> product(2);
  if (!product.is_universe()) {
    return false;
  }
  {
    Congruence_System donor;
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
    donor.insert(2 * A == 1);
    donor.insert(3 * B == -1);
#else
    donor.insert(5 * A == 2);
    donor.insert(7 * B == -3);
#endif
    product.add_recycled_congruences(donor);
  }
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const C_Polyhedron expected = literal_point(3, -2, 6);
  return both_components_match(product, expected) &&
         contains_literal_point(product, 3, -2, 6) &&
         !contains_literal_point(product, 3, -1, 6);
#else
  const C_Polyhedron expected = literal_point(14, -15, 35);
  return both_components_match(product, expected) &&
         contains_literal_point(product, 14, -15, 35) &&
         !contains_literal_point(product, 14, -14, 35);
#endif
}

/*!
  @verifies PPL-SPEC-001448
*/
bool
single_congruence_update_preserves_the_exact_affine_cylinder() {
  const Variable A(0), B(1), C(2);
  Product<C_Polyhedron, Grid> product(3);
  // Query first, then require the single-congruence mutator to update both
  // sides.
  if (!product.is_universe()) {
    return false;
  }
  const Congruence equality(2 * A - B == 1);
  product.add_congruence(equality);
  Generator_System convex_generators;
  convex_generators.insert(point(-B));
  convex_generators.insert(line(A + 2 * B));
  convex_generators.insert(line(C));
  const C_Polyhedron expected_convex(convex_generators);
  Grid_Generator_System grid_generators;
  grid_generators.insert(grid_point(-B));
  grid_generators.insert(grid_line(A + 2 * B));
  grid_generators.insert(grid_line(C));
  const Grid expected_grid(grid_generators);
  if (!product.OK() || product.space_dimension() != 3 ||
      product.domain1() != expected_convex ||
      product.domain2() != expected_grid) {
    return false;
  }
  const auto contains = [&product](const Generator& generator) {
    return product.relation_with(generator).implies(
      Poly_Gen_Relation::subsumes());
  };
  return contains(point(-B - 7 * C)) &&
         contains(point(2 * A + 3 * B + 100 * C)) &&
         contains(point(A + 5 * C, 2)) && !contains(point(0 * C)) &&
         !contains(point(-A - 2 * B));
}

} // namespace

BEGIN_MAIN
DO_TEST(copied_constraint_batches_determine_a_rational_singleton);
DO_TEST(copied_congruence_equalities_determine_a_rational_singleton);
DO_TEST(first_constraint_recycler_receives_a_closed_segment);
DO_TEST(second_constraint_recycler_receives_an_unbounded_ray);
DO_TEST(nonrecycling_constraint_components_receive_the_same_rectangle);
DO_TEST(first_congruence_recycler_preserves_a_bounded_odd_lattice);
DO_TEST(second_congruence_recycler_preserves_two_independent_residues);
DO_TEST(nonrecycling_congruence_components_receive_a_rational_point);
DO_TEST(single_congruence_update_preserves_the_exact_affine_cylinder);
END_MAIN
