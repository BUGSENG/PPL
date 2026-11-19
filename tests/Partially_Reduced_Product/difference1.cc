/* Test product set differences.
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
#include <initializer_list>
#include <sstream>
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001451
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// difference_assign()
/*!
 * @verifies PPL-SPEC-001451
 */
bool
product_difference_keeps_both_bound_and_residue_exclusion_branches() {
  Variable A(0);
  Variable B(1);

  Product prp1(3, UNIVERSE);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A - B %= 0) / 2);

  Product prp2(3);
  prp2.refine_with_constraint(A >= 3);
  prp2.refine_with_congruence((A - B %= 0) / 4);

  const Product known_prp(prp1);
  prp1.difference_assign(prp2);

  // The true difference is the union of the A<3 branch and the residue-2
  // branch. Their componentwise upper bound is the original product.
  const Generator below_cut(point(0*A + 0*B));
  const Generator outside_residue(point(4*A + 2*B));
  bool ok = (prp1 == known_prp)
    && prp1.domain1().relation_with(below_cut)
         .implies(Poly_Gen_Relation::subsumes())
    && prp1.domain2().relation_with(below_cut)
         .implies(Poly_Gen_Relation::subsumes())
    && prp1.domain1().relation_with(outside_residue)
         .implies(Poly_Gen_Relation::subsumes())
    && prp1.domain2().relation_with(outside_residue)
         .implies(Poly_Gen_Relation::subsumes());

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(prp2,  "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return ok;
}

// difference_assign()
/*!
 * @verifies PPL-SPEC-001451
 */
bool
product_difference_handles_fixed_coordinate_complement() {
  Variable A(0);
  Variable B(1);

  Product prp(1);
  prp.refine_with_constraint(A <= 18);
  prp.refine_with_constraint(A >= 18);

  Product prp1(prp);

  Product prp2(1);
  prp2.refine_with_congruence((A %= 18) / 20);

  prp1.difference_assign(prp2);

  bool cons_ok = prp1.is_empty();

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  if (!cons_ok)
    return false;

  prp2.difference_assign(prp1);

  Product known_prp(1);
  known_prp.refine_with_congruence((A %= 18) / 20);

  cons_ok = (prp2 == known_prp);

  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  return cons_ok;
}

// The even input is disjoint from the odd subtrahend.
/*!
 * @verifies PPL-SPEC-001451
 */
bool
product_difference_preserves_disjoint_even_and_odd_classes() {
  Variable A(0);
  Variable B(1);

  Product prp(1);
  prp.refine_with_constraint(A >= 1);
  prp.refine_with_congruence((A %= 0) / 2);

  Product prp1(prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  Product prp2(1);
  prp2.refine_with_constraint(A > 1);
  prp2.refine_with_congruence((A %= 1) / 2);

  print_congruences(prp2, "*** prp2 congruences ***");
  print_constraints(prp2, "*** prp2 constraints ***");

  prp1.difference_assign(prp2);

  const Generator retained(point(2*A));
  bool cons_ok = (prp1 == prp)
    && prp1.domain1().relation_with(retained)
         .implies(Poly_Gen_Relation::subsumes())
    && prp1.domain2().relation_with(retained)
         .implies(Poly_Gen_Relation::subsumes());

  print_congruences(prp1,
                    "*** prp1.difference_assign(prp2) congruences ***");
  print_constraints(prp1,
                    "*** prp1.difference_assign(prp2) constraints ***");

  return cons_ok;
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001451
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x> Difference_Product_Family;
/*!
  @verifies PPL-SPEC-001451
*/
typedef Domain_Product<DOMAIN2x, DOMAIN1x> Reverse_Difference_Product_Family;

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
warm_difference_operands(P &left, P &right, unsigned history) {
  if (history == 1 || history == 2) {
    left.refine_with_constraint(Linear_Expression(0) >= 0);
    right.refine_with_constraint(Linear_Expression(0) >= 0);
  }
  if (history == 2) {
    (void)left.minimized_constraints();
    (void)right.minimized_congruences();
  }
  if (history == 3) {
    std::ostringstream left_dump, right_dump;
    left.ascii_dump(left_dump);
    right.ascii_dump(right_dump);
    P loaded_left, loaded_right;
    std::istringstream left_input(left_dump.str());
    std::istringstream right_input(right_dump.str());
    if (!loaded_left.ascii_load(left_input) ||
        !loaded_right.ascii_load(right_input)) {
      return false;
    }
    left.m_swap(loaded_left);
    right.m_swap(loaded_right);
  }
  return true;
}

// A point belongs to the product precisely when BOTH component generators
// subsume it. Do not use the product's componentwise containment order as
// the only membership oracle.
/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
both_components_keep_point(const P &product, const Generator &value) {
  return product.domain1().relation_with(value).implies(
           Poly_Gen_Relation::subsumes()) &&
         product.domain2().relation_with(value).implies(
           Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
singleton_outside_odd_grid_survives() {
  const Variable A(0);
  for (unsigned history = 0; history != 4; ++history) {
    NNC_Polyhedron singleton(1);
    singleton.add_constraint(A == 0);
    Grid odd(1);
    odd.add_congruence((A %= 1) / 2);
    P left(singleton), right(odd);
    if (!warm_difference_operands(left, right, history)) {
      return false;
    }
    const P saved_left(left), saved_right(right);
    left.difference_assign(right);
    if (left.is_empty() || !both_components_keep_point(left, point(0 * A)) ||
        left != saved_left || right != saved_right || !left.OK()) {
      nout << "singleton/odd-grid failure, history=" << history << '\n';
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
unreduced_products_keep_singletons_outside_odd_grids() {
  return (singleton_outside_odd_grid_survives<
           Difference_Product_Family::Direct_Product>()) &&
         (singleton_outside_odd_grid_survives<
           Reverse_Difference_Product_Family::Direct_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
smash_products_keep_singletons_outside_odd_grids() {
  return (singleton_outside_odd_grid_survives<
           Difference_Product_Family::Smash_Product>()) &&
         (singleton_outside_odd_grid_survives<
           Reverse_Difference_Product_Family::Smash_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
constraint_products_keep_singletons_outside_odd_grids() {
  return (singleton_outside_odd_grid_survives<
           Difference_Product_Family::Constraints_Product>()) &&
         (singleton_outside_odd_grid_survives<
           Reverse_Difference_Product_Family::Constraints_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
congruence_products_keep_singletons_outside_odd_grids() {
  return (singleton_outside_odd_grid_survives<
           Difference_Product_Family::Congruences_Product>()) &&
         (singleton_outside_odd_grid_survives<
           Reverse_Difference_Product_Family::Congruences_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
shape_preserving_products_keep_singletons_outside_odd_grids() {
  return (singleton_outside_odd_grid_survives<
           Difference_Product_Family::Shape_Preserving_Product>()) &&
         (singleton_outside_odd_grid_survives<
           Reverse_Difference_Product_Family::Shape_Preserving_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
independent_halfspace_and_residue_exclusions_survive() {
  const Variable A(0), B(1);
  for (unsigned history = 0; history != 4; ++history) {
    P left(2), right(2);
    left.refine_with_constraint(A >= 0);
    left.refine_with_congruence((A - B %= 0) / 2);
    right.refine_with_constraint(A >= 3);
    right.refine_with_congruence((A - B %= 0) / 4);
    if (!warm_difference_operands(left, right, history)) {
      return false;
    }
    const P saved_right(right);
    left.difference_assign(right);
    // (0,0) fails the removed halfspace; (4,2) fails the removed residue.
    if (!both_components_keep_point(left, point(0 * A + 0 * B)) ||
        !both_components_keep_point(left, point(4 * A + 2 * B)) ||
        right != saved_right || !left.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
all_other_product_policies_keep_both_exclusion_branches() {
  return (independent_halfspace_and_residue_exclusions_survive<
            Difference_Product_Family::Direct_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Difference_Product_Family::Smash_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Difference_Product_Family::Congruences_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Difference_Product_Family::Shape_Preserving_Product>()) &&
         (independent_halfspace_and_residue_exclusions_survive<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Reverse_Difference_Product_Family::Smash_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Reverse_Difference_Product_Family::Congruences_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Reverse_Difference_Product_Family::Shape_Preserving_Product>() &&
          independent_halfspace_and_residue_exclusions_survive<
            Reverse_Difference_Product_Family::Constraints_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
disjoint_parity_inputs_are_preserved() {
  const Variable A(0);
  for (unsigned history = 0; history != 4; ++history) {
    P left(1), right(1);
    left.refine_with_constraint(A >= 1);
    left.refine_with_congruence((A %= 0) / 2);
    right.refine_with_constraint(A > 1);
    right.refine_with_congruence((A %= 1) / 2);
    if (!warm_difference_operands(left, right, history)) {
      return false;
    }
    const P saved_right(right);
    left.difference_assign(right);
    for (int retained : {2, 4, 10}) {
      if (!both_components_keep_point(left, point(retained * A))) {
        return false;
      }
    }
    if (right != saved_right || !left.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
all_product_policies_preserve_disjoint_even_and_odd_inputs() {
  return (disjoint_parity_inputs_are_preserved<
            Difference_Product_Family::Direct_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Difference_Product_Family::Smash_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Difference_Product_Family::Constraints_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Difference_Product_Family::Congruences_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Difference_Product_Family::Shape_Preserving_Product>()) &&
         (disjoint_parity_inputs_are_preserved<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Reverse_Difference_Product_Family::Smash_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Reverse_Difference_Product_Family::Constraints_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Reverse_Difference_Product_Family::Congruences_Product>() &&
          disjoint_parity_inputs_are_preserved<
            Reverse_Difference_Product_Family::Shape_Preserving_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
empty_and_zero_dimensional_differences_match_set_algebra() {
  const Variable A(0);
  for (unsigned history = 0; history != 4; ++history) {
    P left(1), empty(1, EMPTY);
    left.refine_with_constraint(A == 5);
    if (!warm_difference_operands(left, empty, history)) {
      return false;
    }
    const P saved(left);
    left.difference_assign(empty);
    if (!both_components_keep_point(left, point(5 * A)) || left != saved) {
      return false;
    }
    empty.difference_assign(left);
    if (!empty.is_empty() || !empty.OK()) {
      return false;
    }
    P unit(0), bottom(0, EMPTY);
    unit.difference_assign(bottom);
    if (unit.is_empty() || unit.space_dimension() != 0) {
      return false;
    }
    P same_unit(unit);
    unit.difference_assign(same_unit);
    if (!unit.is_empty() || unit.space_dimension() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
empty_operands_and_zero_dimensional_units_keep_their_set_meaning() {
  return (empty_and_zero_dimensional_differences_match_set_algebra<
            Difference_Product_Family::Direct_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Difference_Product_Family::Smash_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Difference_Product_Family::Constraints_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Difference_Product_Family::Congruences_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Difference_Product_Family::Shape_Preserving_Product>()) &&
         (empty_and_zero_dimensional_differences_match_set_algebra<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Reverse_Difference_Product_Family::Smash_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Reverse_Difference_Product_Family::Constraints_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Reverse_Difference_Product_Family::Congruences_Product>() &&
          empty_and_zero_dimensional_differences_match_set_algebra<
            Reverse_Difference_Product_Family::Shape_Preserving_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
self_alias_difference_is_empty() {
  const Variable A(0);
  for (unsigned history = 0; history != 4; ++history) {
    P input(1), unused(1);
    input.refine_with_constraint(A >= -3);
    input.refine_with_congruence((A %= 0) / 2);
    if (!warm_difference_operands(input, unused, history)) {
      return false;
    }
    input.difference_assign(input);
    if (!input.is_empty() || !input.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
self_alias_difference_is_empty_for_every_product_policy() {
  return (self_alias_difference_is_empty<
            Difference_Product_Family::Direct_Product>() &&
          self_alias_difference_is_empty<
            Difference_Product_Family::Smash_Product>() &&
          self_alias_difference_is_empty<
            Difference_Product_Family::Constraints_Product>() &&
          self_alias_difference_is_empty<
            Difference_Product_Family::Congruences_Product>() &&
          self_alias_difference_is_empty<
            Difference_Product_Family::Shape_Preserving_Product>()) &&
         (self_alias_difference_is_empty<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          self_alias_difference_is_empty<
            Reverse_Difference_Product_Family::Smash_Product>() &&
          self_alias_difference_is_empty<
            Reverse_Difference_Product_Family::Constraints_Product>() &&
          self_alias_difference_is_empty<
            Reverse_Difference_Product_Family::Congruences_Product>() &&
          self_alias_difference_is_empty<
            Reverse_Difference_Product_Family::Shape_Preserving_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
incompatible_difference_rejects_without_changing_membership() {
  const Variable A(0);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    P input(1), wrong(2, kind);
    input.refine_with_constraint(A == 7);
    const P saved(input), saved_wrong(wrong);
    bool caught = false;
    try {
      input.difference_assign(wrong);
    } catch (const std::invalid_argument &) {
      caught = true;
    }
    if (!caught || input != saved || wrong != saved_wrong ||
        !both_components_keep_point(input, point(7 * A))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
dimension_mismatch_still_rejects_empty_and_nonempty_subtrahends() {
  return (incompatible_difference_rejects_without_changing_membership<
            Difference_Product_Family::Direct_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Difference_Product_Family::Smash_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Difference_Product_Family::Constraints_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Difference_Product_Family::Congruences_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Difference_Product_Family::Shape_Preserving_Product>()) &&
         (incompatible_difference_rejects_without_changing_membership<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Reverse_Difference_Product_Family::Smash_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Reverse_Difference_Product_Family::Constraints_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Reverse_Difference_Product_Family::Congruences_Product>() &&
          incompatible_difference_rejects_without_changing_membership<
            Reverse_Difference_Product_Family::Shape_Preserving_Product>());
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
closed_polyhedron_products_keep_singletons_outside_odd_grids() {
  return singleton_outside_odd_grid_survives<
           Domain_Product<C_Polyhedron, Grid>::Direct_Product>() &&
         singleton_outside_odd_grid_survives<
           Domain_Product<Grid, C_Polyhedron>::Direct_Product>() &&
         singleton_outside_odd_grid_survives<
           Domain_Product<C_Polyhedron, Grid>::Constraints_Product>() &&
         singleton_outside_odd_grid_survives<
           Domain_Product<Grid, C_Polyhedron>::Constraints_Product>();
}

/*!
  @verifies PPL-SPEC-001451
*/
template <typename P>
bool
bounded_even_difference_keeps_points_from_both_alternatives() {
  const Variable A(0);
  P input(1), removed(1);
  input.refine_with_constraint(A >= 0);
  input.refine_with_constraint(A <= 10);
  input.refine_with_congruence((A %= 0) / 2);
  removed.refine_with_constraint(A >= 4);
  removed.refine_with_congruence((A %= 0) / 4);
  input.difference_assign(removed);
  // Exactly {0,2,6,10} survive. A sound single-product upper approximation
  // may also include4 and8, so no exactness of this finite union is assumed.
  for (int retained : {0, 2, 6, 10}) {
    if (!both_components_keep_point(input, point(retained * A))) {
      return false;
    }
  }
  return input.OK();
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
bounded_mixed_complements_keep_every_required_survivor() {
  return (bounded_even_difference_keeps_points_from_both_alternatives<
            Difference_Product_Family::Direct_Product>() &&
          bounded_even_difference_keeps_points_from_both_alternatives<
            Difference_Product_Family::Constraints_Product>()) &&
         (bounded_even_difference_keeps_points_from_both_alternatives<
            Reverse_Difference_Product_Family::Direct_Product>() &&
          bounded_even_difference_keeps_points_from_both_alternatives<
            Reverse_Difference_Product_Family::Constraints_Product>());
}


/*!
  @verifies PPL-SPEC-001451
*/
template <typename Product>
bool
half_integer_survives_subtraction_of_all_integers() {
  const Variable x(0);
  NNC_Polyhedron half(1);
  half.add_constraint(2*x == 1);
  Grid integers(1);
  integers.add_congruence((x %= 0) / 1);
  Product left(half);
  const Product right(integers);
  left.difference_assign(right);
  const Generator witness = point(x, 2);
  return !left.is_empty()
    && left.domain1().relation_with(witness)
         .implies(Poly_Gen_Relation::subsumes())
    && left.domain2().relation_with(witness)
         .implies(Poly_Gen_Relation::subsumes())
    && left.OK();
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
direct_products_preserve_a_nonintegral_singleton() {
  const bool polyhedron_first
    = half_integer_survives_subtraction_of_all_integers<
        Domain_Product<NNC_Polyhedron, Grid>::Direct_Product>();
  const bool grid_first
    = half_integer_survives_subtraction_of_all_integers<
        Domain_Product<Grid, NNC_Polyhedron>::Direct_Product>();
  return polyhedron_first && grid_first;
}

/*!
  @verifies PPL-SPEC-001451
*/
bool
constraint_products_preserve_a_nonintegral_singleton() {
  const bool polyhedron_first
    = half_integer_survives_subtraction_of_all_integers<
        Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product>();
  const bool grid_first
    = half_integer_survives_subtraction_of_all_integers<
        Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product>();
  return polyhedron_first && grid_first;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_difference_keeps_both_bound_and_residue_exclusion_branches);
  DO_TEST(product_difference_handles_fixed_coordinate_complement);
  DO_TEST(product_difference_preserves_disjoint_even_and_odd_classes);
  DO_TEST(unreduced_products_keep_singletons_outside_odd_grids);
  DO_TEST(smash_products_keep_singletons_outside_odd_grids);
  DO_TEST(constraint_products_keep_singletons_outside_odd_grids);
  DO_TEST(congruence_products_keep_singletons_outside_odd_grids);
  DO_TEST(shape_preserving_products_keep_singletons_outside_odd_grids);
  DO_TEST(all_other_product_policies_keep_both_exclusion_branches);
  DO_TEST(all_product_policies_preserve_disjoint_even_and_odd_inputs);
  DO_TEST(empty_operands_and_zero_dimensional_units_keep_their_set_meaning);
  DO_TEST(self_alias_difference_is_empty_for_every_product_policy);
  DO_TEST(dimension_mismatch_still_rejects_empty_and_nonempty_subtrahends);
  DO_TEST(closed_polyhedron_products_keep_singletons_outside_odd_grids);
  DO_TEST(bounded_mixed_complements_keep_every_required_survivor);
  DO_TEST(direct_products_preserve_a_nonintegral_singleton);
  DO_TEST(constraint_products_preserve_a_nonintegral_singleton);
END_MAIN
