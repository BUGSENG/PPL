/* Test Product<NNC_Polyhedron, Grid>::contains() and
   Product<NNC_Polyhedron, Grid>::strictly_contains().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>
#include <numeric>
#include <vector>
#include "partially_reduced_product_test.hh"

typedef NNC_Polyhedron DOMAIN1;
typedef Grid DOMAIN2;
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// contains()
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

typedef Domain_Product<NNC_Polyhedron, Grid>::Smash_Product Poly_Grid_Smash;
typedef Domain_Product<Grid, NNC_Polyhedron>::Smash_Product Grid_Poly_Smash;
typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product
  Poly_Grid_Constraints;
typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product
  Grid_Poly_Constraints;

struct Interval_Model {
  bool lower_bounded;
  int lower;
  bool lower_open;
  bool upper_bounded;
  int upper;
  bool upper_open;
};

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

struct Product_Model {
  unsigned interval;
  int residue;
  int modulus;
};

Product_Model
product_model(unsigned index) {
  const Product_Model result = {index / 6, int(index % 2),
                                2 + int((index % 6) / 2)};
  return result;
}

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

bool
model_contains(const Product_Model& outer, const Product_Model& inner) {
  // r2 + m2 Z is included in r1 + m1 Z exactly when m1 divides both
  // m2 and r2 - r1.  Nondegenerate interval bounds add no equalities,
  // so neither reduction policy changes the components in this matrix.
  return interval_contains(intervals[outer.interval], intervals[inner.interval])
    && inner.modulus % outer.modulus == 0
    && (inner.residue - outer.residue) % outer.modulus == 0;
}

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

bool
smash_containment_and_strictness_match_interval_and_divisibility_oracles() {
  return containment_matrix<Poly_Grid_Smash>()
    && containment_matrix<Grid_Poly_Smash>();
}

bool
constraints_containment_and_strictness_match_interval_and_divisibility_oracles() {
  return containment_matrix<Poly_Grid_Constraints>()
    && containment_matrix<Grid_Poly_Constraints>();
}

bool
smash_containment_survives_unconstraining_and_cached_value_transfers() {
  return containment_mutation_history<Poly_Grid_Smash>()
    && containment_mutation_history<Grid_Poly_Smash>();
}

bool
constraints_containment_survives_unconstraining_and_cached_value_transfers() {
  return containment_mutation_history<Poly_Grid_Constraints>()
    && containment_mutation_history<Grid_Poly_Constraints>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_containment_combines_bounds_and_modular_information);
  DO_TEST(strict_product_containment_distinguishes_equal_components);
  DO_TEST(smash_containment_and_strictness_match_interval_and_divisibility_oracles);
  DO_TEST(constraints_containment_and_strictness_match_interval_and_divisibility_oracles);
  DO_TEST(smash_containment_survives_unconstraining_and_cached_value_transfers);
  DO_TEST(constraints_containment_survives_unconstraining_and_cached_value_transfers);
END_MAIN
