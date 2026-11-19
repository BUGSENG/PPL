/* Test Product<NNC_Polyhedron, Grid>::concatenate_assign().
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
#include <vector>
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001460
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// concatenate_assign()
/*!
 * @verifies PPL-SPEC-001460
 */
bool
concatenation_reindexes_product_bounds_and_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Product prp1(2);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);

  Product prp2(2);
  prp2.refine_with_constraint(A <= 1);
  prp2.refine_with_constraint(B >= 0);

  prp1.concatenate_assign(prp2);

  Product known_prp(4);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence((A %= 0) / 2);
  known_prp.refine_with_constraint(C <= 1);
  known_prp.refine_with_constraint(D >= 0);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001460
*/
enum class Factor_Geometry {
  RESIDUE_INTERVAL,
  AFFINE_LINE,
  RATIONAL_COSET,
  HALFSPACE,
  POINT,
  FREE,
  ZERO,
  EMPTY_SET
};

/*!
  @verifies PPL-SPEC-001460
*/
dimension_type
factor_dimension(Factor_Geometry g) {
  return g == Factor_Geometry::ZERO          ? 0
         : g == Factor_Geometry::AFFINE_LINE ? 2
                                             : 1;
}

/*!
  @verifies PPL-SPEC-001460
*/
template <typename P>
void
add_literal_factor(P& p, Factor_Geometry g, dimension_type offset) {
  const Variable A(offset), B(offset + 1);
  switch (g) {
  case Factor_Geometry::RESIDUE_INTERVAL:
    p.refine_with_constraint(A >= -2);
    p.refine_with_constraint(A <= 3);
    p.refine_with_congruence((A %= 0) / 2);
    break;
  case Factor_Geometry::AFFINE_LINE:
    p.refine_with_constraint(A - B == 1);
    p.refine_with_congruence((A %= 0) / 2);
    break;
  case Factor_Geometry::RATIONAL_COSET:
    p.refine_with_congruence((2*A %= 1) / 2);
    break;
  case Factor_Geometry::HALFSPACE:
    p.refine_with_constraint(A >= -1);
    break;
  case Factor_Geometry::POINT:
    p.refine_with_constraint(2*A == 1);
    break;
  case Factor_Geometry::FREE:
  case Factor_Geometry::ZERO:
    break;
  case Factor_Geometry::EMPTY_SET:
    p.refine_with_constraint(A <= -1);
    p.refine_with_constraint(A >= 1);
    break;
  }
}

// Coordinates are num/2; these scalar predicates do not query a domain.
/*!
  @verifies PPL-SPEC-001460
*/
bool
literal_factor_point(Factor_Geometry g, const std::vector<int>& nums,
                     dimension_type offset) {
  if (g == Factor_Geometry::ZERO || g == Factor_Geometry::FREE)
    return true;
  const int a = nums[offset];
  switch (g) {
  case Factor_Geometry::RESIDUE_INTERVAL:
    return a >= -4 && a <= 6 && a % 4 == 0;
  case Factor_Geometry::AFFINE_LINE:
    return a - nums[offset + 1] == 2 && a % 4 == 0;
  case Factor_Geometry::RATIONAL_COSET:
    return a % 2 != 0;
  case Factor_Geometry::HALFSPACE:
    return a >= -2;
  case Factor_Geometry::POINT:
    return a == 1;
  case Factor_Geometry::EMPTY_SET:
    return false;
  default:
    return true;
  }
}

/*!
  @verifies PPL-SPEC-001460
*/
template <typename P>
bool
cartesian_factor_history(Factor_Geometry a, Factor_Geometry b,
                         bool alias = false) {
  const dimension_type da = factor_dimension(a), db = factor_dimension(b);
  for (unsigned warm = 0; warm != 4; ++warm) {
    P left(da), right(db);
    add_literal_factor(left, a, 0);
    add_literal_factor(right, b, 0);
    if (warm & 1U)
      (void) left.is_empty();
    if (warm & 2U)
      (void) right.is_empty();
    const P saved_right(right);
    P expected(da + db);
    add_literal_factor(expected, a, 0);
    add_literal_factor(expected, b, da);
    if (alias)
      left.concatenate_assign(left);
    else
      left.concatenate_assign(right);
    if (left.space_dimension() != da + db || left != expected ||
        right != saved_right || !left.OK() || !right.OK())
      return false;
    unsigned cells = 1;
    for (dimension_type i = 0; i < da + db; ++i)
      cells *= 3;
    for (unsigned cell = 0; cell < cells; ++cell) {
      unsigned code = cell;
      std::vector<int> nums(da + db);
      P point(da + db);
      for (dimension_type i = 0; i < da + db; ++i) {
        const int probes[] = {-2, 0, 1};
        nums[i] = probes[code % 3];
        code /= 3;
        point.refine_with_constraint(2 * Variable(i) == nums[i]);
      }
      const bool admitted =
        literal_factor_point(a, nums, 0) && literal_factor_point(b, nums, da);
      if (left.contains(point) != admitted)
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
cartesian_family(Factor_Geometry a, Factor_Geometry b, bool alias = false) {
  return cartesian_factor_history<Product>(a, b, alias) &&
         cartesian_factor_history<
           Domain_Product<NNC_Polyhedron, Grid>::Smash_Product>(a, b,
                                                                alias) &&
         cartesian_factor_history<
           Domain_Product<Grid, NNC_Polyhedron>::Smash_Product>(a, b, alias);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_bounded_residue_intervals_for_all_cache_histories() {
  return cartesian_family(Factor_Geometry::RESIDUE_INTERVAL,
                          Factor_Geometry::RESIDUE_INTERVAL);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_affine_lattice_lines_reindexes_signed_coordinates() {
  return cartesian_family(Factor_Geometry::AFFINE_LINE,
                          Factor_Geometry::AFFINE_LINE);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_rational_cosets_preserves_scaled_periods() {
  return cartesian_family(Factor_Geometry::RATIONAL_COSET,
                          Factor_Geometry::RATIONAL_COSET);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_unbounded_halfspaces_preserves_cartesian_factors() {
  return cartesian_family(Factor_Geometry::HALFSPACE,
                          Factor_Geometry::RATIONAL_COSET);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_singleton_and_free_coordinate_preserves_rank() {
  return cartesian_family(Factor_Geometry::POINT, Factor_Geometry::FREE);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_zero_dimensional_universe_is_identity() {
  return cartesian_family(Factor_Geometry::ZERO,
                          Factor_Geometry::RESIDUE_INTERVAL) &&
         cartesian_family(Factor_Geometry::RESIDUE_INTERVAL,
                          Factor_Geometry::ZERO);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_empty_factor_annihilates_product() {
  return cartesian_family(Factor_Geometry::EMPTY_SET,
                          Factor_Geometry::AFFINE_LINE) &&
         cartesian_family(Factor_Geometry::AFFINE_LINE,
                          Factor_Geometry::EMPTY_SET);
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_self_alias_replicates_independent_factors() {
  return cartesian_family(Factor_Geometry::RESIDUE_INTERVAL,
                          Factor_Geometry::RESIDUE_INTERVAL, true) &&
         cartesian_family(Factor_Geometry::AFFINE_LINE,
                          Factor_Geometry::AFFINE_LINE, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenation_reindexes_product_bounds_and_congruences);
  DO_TEST(concatenate_bounded_residue_intervals_for_all_cache_histories);
  DO_TEST(concatenate_affine_lattice_lines_reindexes_signed_coordinates);
  DO_TEST(concatenate_rational_cosets_preserves_scaled_periods);
  DO_TEST(concatenate_unbounded_halfspaces_preserves_cartesian_factors);
  DO_TEST(concatenate_singleton_and_free_coordinate_preserves_rank);
  DO_TEST(concatenate_zero_dimensional_universe_is_identity);
  DO_TEST(concatenate_empty_factor_annihilates_product);
  DO_TEST(concatenate_self_alias_replicates_independent_factors);
END_MAIN
