/* Test Product<>::is_disjoint().
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <array>
#include <numeric>
#include <vector>

using namespace Parma_Polyhedra_Library::IO_Operators;
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {


// is_disjoint_from(prp), due to the Polyhedra.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
disjoint_polyhedron_components_imply_reduced_product_disjointness() {
  Variable B(1);

  Product prp1(12);
  Product prp2(12);
  prp1.refine_with_constraint(B < 2);
  prp2.refine_with_constraint(B > 3);
  bool ok = prp1.is_disjoint_from(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// is_disjoint_from(prp), due to the Grids.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
disjoint_grid_components_imply_reduced_product_disjointness() {
  Variable A(0);

  Product prp1(3);
  prp1.refine_with_congruence((A %= 0) / 7);

  Product prp2(3);
  prp2.refine_with_congruence((A %= 1) / 7);

  bool ok = prp1.is_disjoint_from(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// is_disjoint_from(prp), due to either.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
either_component_can_establish_reduced_product_disjointness() {
  Variable A(0);

  Product prp1(3);
  prp1.refine_with_congruence((A %= 0) / 7);
  Product prp2(3);
  prp2.refine_with_congruence((A %= 1) / 7);
  prp1.refine_with_constraint(A < 3);
  prp2.refine_with_constraint(A > 3);

  bool ok = prp1.is_disjoint_from(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// is_disjoint_from(prp), due to both.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
intersecting_components_do_not_establish_reduced_product_disjointness() {
  Variable A(0);

  Product prp1(3);
  prp1.refine_with_congruence((A %= 1) / 7);
  Product prp2(3);
  prp2.refine_with_congruence((A %= 1) / 14);
  prp1.refine_with_constraint(A < 6);
  prp2.refine_with_constraint(A > 3);

  bool ok = !prp1.is_disjoint_from(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// is_disjoint_from(prp), due to the intersection of the entire direct
// products (i.e. the prp1 and prp2 polyhedron components intersect, as
// do the grid components).
/*!
 * @verifies PPL-SPEC-001444
 */
bool
relational_contradiction_establishes_product_disjointness() {
  Variable A(0);
  Variable B(1);

  Product prp1(2);
  prp1.refine_with_constraint(A <= 4);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_constraint(A - B <= 0);
  prp1.refine_with_constraint(A - B >= 2);
  prp1.refine_with_congruence((A %= 0) / 2);
  prp1.refine_with_congruence((A %= 0) / 4);

  Product prp2(2);
  prp2.refine_with_constraint(A <= 4);
  prp2.refine_with_constraint(A <= 0);
  prp2.refine_with_constraint(A + B >= 4);
  prp2.refine_with_constraint(A + B <= 6);
  // Same grid as prp1.
  prp2.refine_with_congruence((A %= 0) / 2);
  prp2.refine_with_congruence((A %= 0) / 4);

  bool ok = prp1.is_disjoint_from(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Smash_Product Poly_Grid_Smash;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Smash_Product Grid_Poly_Smash;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product
  Poly_Grid_Constraints;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product
  Grid_Poly_Constraints;

/*!
  @verifies PPL-SPEC-001444
*/
struct Interval_Model {
  bool lower_bounded;
  int lower;
  bool lower_open;
  bool upper_bounded;
  int upper;
  bool upper_open;
};

/*!
  @verifies PPL-SPEC-001444
*/
const std::array<Interval_Model, 8> intervals = {{
  {false, 0, false, false, 0, false},
  {true, -2, false, true, 2, false},
  {true, -2, true, true, 2, true},
  {true, -1, false, true, 1, false},
  {true, -1, true, true, 1, true},
  {true, 0, false, true, 3, false},
  {true, 0, false, true, 3, true},
  {true, -3, false, true, 0, false}
}};

/*!
  @verifies PPL-SPEC-001444
*/
struct Product_Model {
  unsigned interval;
  int residue;
  int modulus;
};

/*!
  @verifies PPL-SPEC-001444
*/
Product_Model
product_model(unsigned index) {
  const Product_Model result = {index / 6, int(index % 2),
                                2 + int((index % 6) / 2)};
  return result;
}

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P>
P
build_model(const Product_Model& model) {
  const Variable A(0);
  const Interval_Model& interval = intervals[model.interval];
  P value(1);
  if (interval.lower_bounded)
    value.refine_with_constraint(interval.lower_open
                                 ? A > interval.lower
                                 : A >= interval.lower);
  if (interval.upper_bounded)
    value.refine_with_constraint(interval.upper_open
                                 ? A < interval.upper
                                 : A <= interval.upper);
  value.refine_with_congruence((A %= model.residue) / model.modulus);
  return value;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
intervals_are_disjoint(const Interval_Model& left, const Interval_Model& right) {
  return (left.upper_bounded && right.lower_bounded
          && (left.upper < right.lower
              || (left.upper == right.lower
                  && (left.upper_open || right.lower_open))))
    || (right.upper_bounded && left.lower_bounded
        && (right.upper < left.lower
            || (right.upper == left.lower
                && (right.upper_open || left.lower_open))));
}

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P>
bool
disjointness_matrix() {
  std::vector<P> values;
  for (unsigned i = 0; i != intervals.size() * 6; ++i)
    values.push_back(build_model<P>(product_model(i)));
  for (unsigned i = 0; i != intervals.size() * 6; ++i) {
    const Product_Model left = product_model(i);
    for (unsigned j = 0; j != intervals.size() * 6; ++j) {
      const Product_Model right = product_model(j);
      const P& x = values[i];
      const P& y = values[j];
      // By the generalized Chinese remainder theorem, the two lattices
      // intersect exactly when gcd(m1, m2) divides r2 - r1.
      const bool expected
        = intervals_are_disjoint(intervals[left.interval],
                                 intervals[right.interval])
        || (right.residue - left.residue)
           % std::gcd(left.modulus, right.modulus) != 0;
      if (x.is_disjoint_from(y) != expected
          || y.is_disjoint_from(x) != expected
          || x.is_disjoint_from(y) != expected || !x.OK() || !y.OK()) {
        nout << "disjointness models " << i << ", " << j << " failed\n";
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P>
bool
disjointness_mutation_history() {
  const Variable A(0);
  for (int cut = -3; cut <= 3; ++cut) {
    P left(1);
    left.refine_with_constraint(A < cut);
    left.refine_with_congruence((A %= 0) / 2);
    P right(1);
    right.refine_with_constraint(A >= cut);
    right.refine_with_congruence((A %= 0) / 2);
    if (!left.is_disjoint_from(right))
      return false;
    P saved(left);
    left.unconstrain(A);
    if (left.is_disjoint_from(right) || !saved.is_disjoint_from(right))
      return false;
    left.m_swap(saved);
    if (!left.is_disjoint_from(right) || saved.is_disjoint_from(right))
      return false;
    saved = left;
    if (!saved.is_disjoint_from(right))
      return false;
    saved.add_space_dimensions_and_project(1);
    right.add_space_dimensions_and_embed(1);
    if (!saved.is_disjoint_from(right) || !saved.OK() || !right.OK())
      return false;
  }
  // This query is componentwise: both components intersect although the
  // actual products {0} and the empty set have an empty intersection.
  P left(1);
  left.refine_with_constraint(A >= 0);
  left.refine_with_constraint(A <= 2);
  left.refine_with_congruence((A %= 0) / 4);
  P right(1);
  right.refine_with_constraint(A >= 1);
  right.refine_with_constraint(A <= 3);
  right.refine_with_congruence((A %= 0) / 4);
  return !left.is_disjoint_from(right);
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_disjointness_matches_interval_contact_and_residue_compatibility() {
  return disjointness_matrix<Poly_Grid_Smash>()
    && disjointness_matrix<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_disjointness_matches_interval_contact_and_residue_compatibility() {
  return disjointness_matrix<Poly_Grid_Constraints>()
    && disjointness_matrix<Grid_Poly_Constraints>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_disjointness_survives_cached_mutations_without_claiming_exactness() {
  return disjointness_mutation_history<Poly_Grid_Smash>()
    && disjointness_mutation_history<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_disjointness_survives_cached_mutations_without_claiming_exactness() {
  return disjointness_mutation_history<Poly_Grid_Constraints>()
    && disjointness_mutation_history<Grid_Poly_Constraints>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(disjoint_polyhedron_components_imply_reduced_product_disjointness);
  DO_TEST(disjoint_grid_components_imply_reduced_product_disjointness);
  DO_TEST(either_component_can_establish_reduced_product_disjointness);
  DO_TEST(intersecting_components_do_not_establish_reduced_product_disjointness);
  DO_TEST(relational_contradiction_establishes_product_disjointness);
  DO_TEST(smash_disjointness_matches_interval_contact_and_residue_compatibility);
  DO_TEST(constraints_disjointness_matches_interval_contact_and_residue_compatibility);
  DO_TEST(smash_disjointness_survives_cached_mutations_without_claiming_exactness);
  DO_TEST(constraints_disjointness_survives_cached_mutations_without_claiming_exactness);
END_MAIN
