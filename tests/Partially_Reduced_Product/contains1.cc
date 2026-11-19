/* Test Product<NNC_Polyhedron, Grid>::contains() and
   Product<NNC_Polyhedron, Grid>::strictly_contains().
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
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// contains()
/*!
 * @verifies PPL-SPEC-001447
 */
bool
product_containment_combines_bounds_and_modular_information() {
  Variable A(0);

  Product prp1(1);
  prp1.refine_with_constraint(A <= 3);
  prp1.refine_with_congruence((A %= 3) / 2);

  Product prp2(1);
  prp2.refine_with_constraint(A <= 3);
  prp2.refine_with_congruence(A %= 3);

  bool ok1 = !prp1.contains(prp2);

  prp2.refine_with_congruence((A %= 1) / 4);

  bool ok2 = prp1.contains(prp2);

  prp1.refine_with_congruence((A == 1) / 0);
  prp2.refine_with_constraint(A <= 2);
  prp2.refine_with_constraint(A >= -1);
  prp2.refine_with_congruence((A %= 1) / 3);

  bool ok3 = !prp1.contains(prp2);

  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");

  return ok1 && ok2 && ok3;
}

// strictly_contains()
/*!
 * @verifies PPL-SPEC-001447
 */
bool
strict_product_containment_distinguishes_equal_components() {
  Variable A(0);

  Product prp1(1);
  prp1.refine_with_constraint(A <= 2);
  prp1.refine_with_congruence(A %= 0);

  Product prp2(1);
  prp2.refine_with_constraint(A <= 1);
  prp2.refine_with_congruence(A %= 0);

  bool ok1 = prp1.strictly_contains(prp2);

  prp1.refine_with_constraint(A <= 1);
  prp2.refine_with_congruence((A %= 1) /2);

  bool ok2 = prp1.strictly_contains(prp2);

  prp1.refine_with_congruence((A %= 1) /2);

  bool ok3 = !prp1.strictly_contains(prp2);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok1 && ok2 && ok3;
}

/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Smash_Product Poly_Grid_Smash;
/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Smash_Product Grid_Poly_Smash;
/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product
  Poly_Grid_Constraints;
/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product
  Grid_Poly_Constraints;

/*!
  @verifies PPL-SPEC-001447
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
  @verifies PPL-SPEC-001447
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
  @verifies PPL-SPEC-001447
*/
struct Product_Model {
  unsigned interval;
  int residue;
  int modulus;
};

/*!
  @verifies PPL-SPEC-001447
*/
Product_Model
product_model(unsigned index) {
  const Product_Model result = {index / 6, int(index % 2),
                                2 + int((index % 6) / 2)};
  return result;
}

/*!
  @verifies PPL-SPEC-001447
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
  @verifies PPL-SPEC-001447
*/
bool
interval_contains(const Interval_Model& outer, const Interval_Model& inner) {
  const bool lower = !outer.lower_bounded
    || (inner.lower_bounded
        && (outer.lower < inner.lower
            || (outer.lower == inner.lower
                && (!outer.lower_open || inner.lower_open))));
  const bool upper = !outer.upper_bounded
    || (inner.upper_bounded
        && (outer.upper > inner.upper
            || (outer.upper == inner.upper
                && (!outer.upper_open || inner.upper_open))));
  return lower && upper;
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
model_contains(const Product_Model& outer, const Product_Model& inner) {
  // r2 + m2 Z is included in r1 + m1 Z exactly when m1 divides both
  // m2 and r2 - r1.  Nondegenerate interval bounds add no equalities,
  // so neither reduction policy changes the components in this matrix.
  return interval_contains(intervals[outer.interval], intervals[inner.interval])
    && inner.modulus % outer.modulus == 0
    && (inner.residue - outer.residue) % outer.modulus == 0;
}

/*!
  @verifies PPL-SPEC-001447
*/
template <typename P>
bool
containment_matrix() {
  std::vector<P> values;
  for (unsigned i = 0; i != intervals.size() * 6; ++i)
    values.push_back(build_model<P>(product_model(i)));
  for (unsigned i = 0; i != intervals.size() * 6; ++i) {
    const Product_Model outer = product_model(i);
    for (unsigned j = 0; j != intervals.size() * 6; ++j) {
      const Product_Model inner = product_model(j);
      const P& x = values[i];
      const P& y = values[j];
      const bool expected = model_contains(outer, inner);
      const bool strict = expected && !model_contains(inner, outer);
      if (x.contains(y) != expected || x.strictly_contains(y) != strict
          || x.contains(y) != expected || !x.OK() || !y.OK()) {
        nout << "containment models " << i << ", " << j << " failed\n";
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001447
*/
template <typename P>
bool
containment_mutation_history() {
  const Variable A(0);
  for (int translation = -3; translation <= 3; ++translation) {
    P outer(1);
    outer.refine_with_constraint(A >= translation - 4);
    outer.refine_with_constraint(A <= translation + 4);
    outer.refine_with_congruence((A %= translation) / 2);
    P inner(1);
    inner.refine_with_constraint(A >= translation - 2);
    inner.refine_with_constraint(A <= translation + 2);
    inner.refine_with_congruence((A %= translation) / 4);
    if (!outer.contains(inner) || !outer.strictly_contains(inner)
        || inner.contains(outer))
      return false;
    P saved(inner);
    inner.unconstrain(A);
    if (outer.contains(inner) || !inner.strictly_contains(outer)
        || !outer.contains(saved))
      return false;
    inner = outer;
    if (!outer.contains(inner) || outer.strictly_contains(inner)
        || inner.strictly_contains(outer))
      return false;
    inner.m_swap(saved);
    if (!outer.strictly_contains(inner) || outer.strictly_contains(saved))
      return false;
    inner.add_space_dimensions_and_embed(1);
    outer.add_space_dimensions_and_embed(1);
    if (!outer.strictly_contains(inner) || !inner.OK() || !outer.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_containment_and_strictness_match_interval_and_divisibility_oracles() {
  return containment_matrix<Poly_Grid_Smash>()
    && containment_matrix<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_containment_and_strictness_match_interval_and_divisibility_oracles() {
  return containment_matrix<Poly_Grid_Constraints>()
    && containment_matrix<Grid_Poly_Constraints>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_containment_survives_unconstraining_and_cached_value_transfers() {
  return containment_mutation_history<Poly_Grid_Smash>()
    && containment_mutation_history<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_containment_survives_unconstraining_and_cached_value_transfers() {
  return containment_mutation_history<Poly_Grid_Constraints>()
    && containment_mutation_history<Grid_Poly_Constraints>();
}


/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Direct_Product Poly_Grid_Direct;
/*!
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Direct_Product Grid_Poly_Direct;

/*!
  @verifies PPL-SPEC-001447
*/
struct Equality_Lattice {
  int residue;
  int period;
  int scale;
};

/*!
  @verifies PPL-SPEC-001447
*/
const std::array<Equality_Lattice, 8> equality_lattices = {{
  {0, 2, 1}, {1, 2, 1}, {0, 3, 1}, {1, 3, 1},
  {2, 4, 1}, {-2, 4, 1}, {7, 3, 1}, {1, 3, 2}
}};

/*!
  @verifies PPL-SPEC-001447
*/
int
canonical_residue(const Equality_Lattice& lattice) {
  const int residue = lattice.residue % lattice.period;
  return residue < 0 ? residue + lattice.period : residue;
}

/*!
  @verifies PPL-SPEC-001447
*/
template <typename P>
P
equality_model(unsigned geometry, unsigned lattice_index) {
  const Variable A(0);
  P value(1);
  // The eight distinct intervals have width at least twelve when bounded,
  // so each meets every lattice below. None has a singleton affine hull.
  if (geometry != 0 && geometry != 7) {
    const int lower = geometry == 5 ? -5 : -6;
    if (geometry == 2 || geometry == 4)
      value.refine_with_constraint(A > lower);
    else
      value.refine_with_constraint(A >= lower);
  }
  if (geometry != 0 && geometry != 6) {
    const int upper = geometry == 5 ? 7 : 6;
    if (geometry == 2 || geometry == 3)
      value.refine_with_constraint(A < upper);
    else
      value.refine_with_constraint(A <= upper);
  }
  const Equality_Lattice& lattice = equality_lattices[lattice_index];
  value.refine_with_congruence((lattice.scale*A
                               %= lattice.scale*lattice.residue)
                              / (lattice.scale*lattice.period));
  return value;
}

/*!
  @verifies PPL-SPEC-001447
*/
template <typename P>
bool
componentwise_equality_geometry_and_lattice_matrix() {
  std::vector<P> values;
  for (unsigned geometry = 0; geometry != 8; ++geometry)
    for (unsigned lattice = 0; lattice != equality_lattices.size(); ++lattice)
      values.push_back(equality_model<P>(geometry, lattice));
  for (unsigned i = 0; i != values.size(); ++i) {
    for (unsigned j = 0; j != values.size(); ++j) {
      const Equality_Lattice& left = equality_lattices[i % 8];
      const Equality_Lattice& right = equality_lattices[j % 8];
      // Equality is specified componentwise. Positive-width interval bounds
      // are unchanged by reduction, and proper congruences add no equality
      // to a polyhedron. Two one-dimensional cosets are equal exactly when
      // their positive periods and canonical residues are equal.
      const bool expected = i / 8 == j / 8
        && left.period == right.period
        && canonical_residue(left) == canonical_residue(right);
      if ((values[i] == values[j]) != expected
          || (values[j] == values[i]) != expected
          || (values[i] != values[j]) == expected
          || !values[i].OK() || !values[j].OK()) {
        nout << "equality models " << i << ", " << j << " failed\n";
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001447
*/
template <typename P>
bool
equality_survives_caching_transfers_and_dimension_changes() {
  const Variable A(0), B(1);
  P original = equality_model<P>(1, 4);
  P equivalent = equality_model<P>(1, 5);
  if (original != equivalent)
    return false;
  (void) original.domain1();
  (void) original.domain2();
  P saved(original);
  // An idempotent refinement clears the lazy reduction flag without changing
  // either interval or lattice; cached and dirty comparisons must agree.
  equivalent.refine_with_constraint(A <= 6);
  if (original != equivalent || equivalent != saved)
    return false;
  original.refine_with_constraint(A >= -5);
  if (original == saved || saved == original)
    return false;
  P assigned(1, EMPTY);
  assigned = original;
  if (assigned != original)
    return false;
  saved.m_swap(original);
  if (original != equivalent || saved != assigned)
    return false;
  // Different dimensions compare unequal, as promised by operator==.
  assigned.add_space_dimensions_and_embed(1);
  if (assigned == saved || saved == assigned)
    return false;
  P extended(saved);
  extended.add_space_dimensions_and_embed(1);
  if (assigned != extended)
    return false;
  assigned.refine_with_constraint(B == 3);
  if (assigned == extended || extended == assigned)
    return false;
  extended.refine_with_congruence((B %= 3) / 0);
  if (assigned != extended)
    return false;
  assigned.remove_higher_space_dimensions(1);
  if (assigned != saved || !assigned.OK() || !extended.OK()
      || !original.OK() || !equivalent.OK())
    return false;
  return true;
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_polyhedron_grid_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Poly_Grid_Direct>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_polyhedron_grid_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Poly_Grid_Direct>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_grid_polyhedron_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Grid_Poly_Direct>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_grid_polyhedron_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Grid_Poly_Direct>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_polyhedron_grid_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Poly_Grid_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_polyhedron_grid_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Poly_Grid_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_grid_polyhedron_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_grid_polyhedron_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_polyhedron_grid_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Poly_Grid_Constraints>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_polyhedron_grid_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Poly_Grid_Constraints>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_grid_polyhedron_equality_matches_independent_interval_and_coset_models() {
  return componentwise_equality_geometry_and_lattice_matrix<Grid_Poly_Constraints>();
}

/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_grid_polyhedron_equality_survives_cache_and_value_histories() {
  return equality_survives_caching_transfers_and_dimension_changes<Grid_Poly_Constraints>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_containment_combines_bounds_and_modular_information);
  DO_TEST(strict_product_containment_distinguishes_equal_components);
  DO_TEST(smash_containment_and_strictness_match_interval_and_divisibility_oracles);
  DO_TEST(constraints_containment_and_strictness_match_interval_and_divisibility_oracles);
  DO_TEST(smash_containment_survives_unconstraining_and_cached_value_transfers);
  DO_TEST(constraints_containment_survives_unconstraining_and_cached_value_transfers);
  DO_TEST(direct_polyhedron_grid_equality_matches_independent_interval_and_coset_models);
  DO_TEST(direct_polyhedron_grid_equality_survives_cache_and_value_histories);
  DO_TEST(direct_grid_polyhedron_equality_matches_independent_interval_and_coset_models);
  DO_TEST(direct_grid_polyhedron_equality_survives_cache_and_value_histories);
  DO_TEST(smash_polyhedron_grid_equality_matches_independent_interval_and_coset_models);
  DO_TEST(smash_polyhedron_grid_equality_survives_cache_and_value_histories);
  DO_TEST(smash_grid_polyhedron_equality_matches_independent_interval_and_coset_models);
  DO_TEST(smash_grid_polyhedron_equality_survives_cache_and_value_histories);
  DO_TEST(constraints_polyhedron_grid_equality_matches_independent_interval_and_coset_models);
  DO_TEST(constraints_polyhedron_grid_equality_survives_cache_and_value_histories);
  DO_TEST(constraints_grid_polyhedron_equality_matches_independent_interval_and_coset_models);
  DO_TEST(constraints_grid_polyhedron_equality_survives_cache_and_value_histories);
END_MAIN
