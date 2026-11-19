/* Test Smash_Product.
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

using namespace Parma_Polyhedra_Library::IO_Operators;
#define REVERSED_TEST
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001448
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product CProduct;
/*!
  @verifies PPL-SPEC-001434
  @verifies PPL-SPEC-001435
  @verifies PPL-SPEC-001436
  @verifies PPL-SPEC-001438
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001447
  @verifies PPL-SPEC-001448
  @verifies PPL-SPEC-001449
  @verifies PPL-SPEC-001450
  @verifies PPL-SPEC-001451
  @verifies PPL-SPEC-001461
  @verifies PPL-SPEC-001463
  @verifies PPL-SPEC-001465
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Smash_Product SProduct;

namespace {

// Product(dims, type); == and !=
/*!
  @verifies PPL-SPEC-001438
*/
bool
incompatible_residues_make_smash_product_empty() {
  Variable A(0);

  SProduct sp1(3);
  SProduct sp2(3, EMPTY);

  bool ok = (sp1 != sp2);

  if (!ok)
    return false;

  sp1.refine_with_congruence((A %= 0) / 4);
  sp1.refine_with_congruence((A %= 1) / 4);

  ok = (sp1 == sp2);

  ok = ok && sp1.OK() && sp2.OK();

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");

  return ok;
}

// operator=
/*!
  @verifies PPL-SPEC-001435
*/
bool
assignment_preserves_latent_empty_smash_product() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs(A + B <= 9);

  SProduct sp1(2);
  sp1.refine_with_congruence((A %= 9) / 19);
  sp1.refine_with_congruence((A %= 8) / 19);
  const SProduct copied(sp1);
  SProduct sp2(2);
  sp2 = sp1;

  bool ok = (sp1 == sp2 && copied == sp2);

  ok = ok && sp1.OK() && sp2.OK() && copied.OK();

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");

  return ok;
}

// ok(), not reduced.
/*!
  @verifies PPL-SPEC-001465
*/
bool
unreduced_empty_smash_product_passes_invariant_check() {
  Variable A(0);
  Variable B(1);

  bool ok;

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 0);
  sp.refine_with_congruence((A %= 1) / 3);

  ok = sp.is_empty() && sp.OK();

  print_constraints(sp, "*** sp constraints ***");
  print_congruences(sp, "*** sp congruences ***");

  return ok;
}

/*! Each descriptor accessor must propagate a latent empty component.
 * @verifies PPL-SPEC-001438
 * @verifies PPL-SPEC-001443
 * @verifies PPL-SPEC-001444
 */
bool
descriptor_queries_propagate_smash_product_emptiness() {
  const Variable A(0);
  for (unsigned query = 0; query != 4; ++query) {
    SProduct product(2);
    product.refine_with_constraint(A >= 1);
    product.refine_with_constraint(A <= 0);
    product.refine_with_congruence((A %= 1) / 3);
    if (!product.OK())
      return false;

    const Grid extracted = query < 2
      ? Grid(query == 0 ? product.congruences()
                        : product.minimized_congruences())
      : Grid(query == 2 ? product.constraints()
                        : product.minimized_constraints());
    if (!extracted.is_empty() || !product.is_empty() || !product.is_bounded()
        || !product.is_topologically_closed() || !product.domain1().is_empty()
        || !product.domain2().is_empty() || !product.OK())
      return false;
  }
  return true;
}

// Building from inequality constraints()
/*!
  @verifies PPL-SPEC-001436
*/
bool
construct_smash_product_from_inequality_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A - C <= 8);
  cs.insert(A - C >= 9);

  try {
    SProduct sp(cs);
   }
  catch (const std::invalid_argument& e) {
    nout << "cs contains an inequality constraint: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Building from equality congruences()
/*!
  @verifies PPL-SPEC-001436
*/
bool
construct_smash_product_from_equality_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs1;
  cgs1.insert((A - C %= 8) / 0);
  Congruence_System cgs2;
  cgs2.insert((A - C %= 9) / 0);
  cgs2.insert((B %= 21) / 0);

  SProduct sp(cgs1);

  bool ok = sp.OK();

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// refine_with_congruences
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_smash_product_with_coupled_congruence_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((A + B %= 0) / 2);
  cgs.insert((B %= 0) / 2);
  cgs.insert(A + B == 0);

  SProduct sp(2);

  sp.refine_with_congruences(cgs);

  Grid gr(cgs);

  SProduct known_sp(gr);

  bool ok = (sp == known_sp);

  print_constraints(sp, "*** sp constraints ***");
  print_congruences(sp, "*** sp congruences ***");

  return ok;
}

// is_bounded().
/*!
  @verifies PPL-SPEC-001444
*/
bool
empty_smash_product_is_bounded() {
  Variable A(0);
  Variable B(1);

  bool ok;

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 0);
  sp.refine_with_congruence((A %= 1) / 3);

  ok = sp.is_bounded();
  ok = ok && sp.OK();

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// space_dimension()
/*!
  @verifies PPL-SPEC-001434
*/
bool
smash_product_reports_ambient_dimension() {
  Variable A(0);
  Variable E(4);

  Constraint_System cs(A + E < 9);

  SProduct sp(5);
  sp.refine_with_constraints(cs);

  bool smash_ok = (sp.space_dimension() == 5);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return smash_ok;
}

// affine_dimension()
/*!
  @verifies PPL-SPEC-001434
*/
bool
smash_product_affine_dimension_tracks_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_constraint(A - C <= 9);
  sp.refine_with_constraint(A - C >= 9);
  sp.refine_with_constraint(B >= 2);

  bool smash_ok = sp.space_dimension() == 3;
  smash_ok = smash_ok && sp.affine_dimension() == 2;

  if (smash_ok) {
    sp.refine_with_constraint(A - C >= 4);
    sp.refine_with_constraint(A - C <= 4);

    smash_ok = smash_ok && sp.affine_dimension() == 0;
  }

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return smash_ok;
}

// contains()
/*!
  @verifies PPL-SPEC-001447
*/
bool
smash_product_contains_and_strictly_contains_refinements() {
  Variable A(0);

  SProduct sp1(1);
  sp1.refine_with_constraint(A <= 3);
  sp1.refine_with_congruence((A %= 1) / 2);

  SProduct sp2(1);
  sp2.refine_with_constraint(A <= 3);
  sp2.refine_with_constraint(A >= 4);
  sp2.refine_with_congruence((A %= 0) / 2);

  bool smash_ok1 = sp1.contains(sp2) && sp1.strictly_contains(sp2);

  print_constraints(sp1, "*** sp1 constraints ***");
  print_congruences(sp1, "*** sp1 congruences ***");

  if (!smash_ok1)
    return smash_ok1;

  SProduct sp3(1);
  sp3.refine_with_constraint(A <= 3);
  sp3.refine_with_congruence((A %= 1) / 2);

  SProduct sp4(1);
  sp4.refine_with_constraint(A <= 4);
  sp4.refine_with_congruence((A %= 0) / 2);
  sp4.refine_with_congruence((A %= 1) / 2);

  bool smash_ok2 = sp3.contains(sp4) && sp3.strictly_contains(sp4);

  print_constraints(sp3, "*** sp3 constraints ***");
  print_congruences(sp3, "*** sp3 congruences ***");

  if (!smash_ok2)
    return smash_ok2;

  SProduct sp5(1);
  sp5.refine_with_constraint(A <= 3);
  sp5.refine_with_constraint(A >= 4);
  sp5.refine_with_congruence((A %= 1) / 2);
  sp5.refine_with_congruence((A %= 0) / 2);

  SProduct sp6(1, EMPTY);

  bool smash_ok3 = sp5.contains(sp6) && !sp5.strictly_contains(sp6);

  print_constraints(sp5, "*** sp5 constraints ***");
  print_congruences(sp5, "*** sp5 congruences ***");

  return smash_ok3;
}

// intersection_assign()
/*!
  @verifies PPL-SPEC-001449
*/
bool
smash_product_intersection_combines_bounds_and_periods() {
  Variable A(0);
  Variable B(1);

  SProduct sp1(3);
  sp1.refine_with_constraint(A >= 0);
  sp1.refine_with_congruence((A %= 0) / 2);

  SProduct sp2(3);
  sp2.refine_with_constraint(A <= 0);
  sp2.refine_with_congruence((A %= 0) / 1);

  sp1.intersection_assign(sp2);

  SProduct known_sp(3);
  known_sp.refine_with_constraint(A == 0);

  bool smash_ok1 = !(sp1 == known_sp);
  if (!smash_ok1) {
    print_congruences(sp1, "*** sp1 congruences ***");
    print_constraints(sp1, "*** sp1 constraints ***");
    print_congruences(sp2, "*** sp2 congruences ***");
    print_constraints(sp2, "*** sp2 constraints ***");
    return smash_ok1;
  }

  sp2.refine_with_constraint(A >= 1);
  sp1.intersection_assign(sp2);

  known_sp.refine_with_constraint(A == 1);

  bool smash_ok2 = (sp1 == known_sp);

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");
  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  return smash_ok2;
}

// upper_bound_assign(sp2)
/*!
  @verifies PPL-SPEC-001450
*/
bool
smash_product_join_combines_fixed_points() {
  Variable A(0);
  Variable B(1);

  SProduct sp(1);
  sp.refine_with_constraint(A <= 18);
  sp.refine_with_constraint(A >= 18);

  SProduct sp1(sp);

  SProduct sp2(1);
  sp2.refine_with_congruence((A %= 19) / 20);
  sp2.refine_with_congruence((A %= 18) / 20);

  sp1.upper_bound_assign(sp2);

  bool smash_ok = (sp1 == sp);

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");

  if (!smash_ok)
    return false;

  sp2.upper_bound_assign(sp1);

  smash_ok = (sp2 == sp);

  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  return smash_ok;
}

// upper_bound_assign_if_exact()
/*!
  @verifies PPL-SPEC-001450
*/
bool
exact_smash_product_join_propagates_empty_grid_component() {
  Variable A(0);
  Variable B(1);

  SProduct sp(3);
  sp.refine_with_congruence((A %= 0) / 2);
  sp.refine_with_congruence((B %= 0) / 2);

  SProduct sp1(sp);

  SProduct sp2(3);
  sp2.refine_with_congruence((A %= 1) / 3);
  sp2.refine_with_congruence((B %= 1) / 3);

  bool smash_ok = (!sp1.upper_bound_assign_if_exact(sp2)
                   && !sp2.upper_bound_assign_if_exact(sp1));

  if (!smash_ok) {
    print_congruences(sp1, "*** sp1 congruences ub exact ***");
    print_constraints(sp1, "*** sp1 constraints ub exact ***");
    print_congruences(sp2, "*** sp2 congruences ub exact ***");
    print_constraints(sp2, "*** sp2 constraints ub exact ***");
    return false;
  }

  smash_ok = (sp == sp1);

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");
  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  if (!smash_ok)
    return false;

  // The grid component is empty so that the smash product
  // reduces the polyhedron component to empty.
  sp1.refine_with_congruence((B %= 1) / 2);
  sp1.refine_with_congruence((B %= 0) / 2);

  // The polyhedron component is empty so that the smash product
  // reduces the grid component to empty.
  sp2.refine_with_constraint(B >= 1);
  sp2.refine_with_constraint(B <= 0);

  smash_ok = sp1.upper_bound_assign_if_exact(sp2)
   && sp2.upper_bound_assign_if_exact(sp1);

  if (!smash_ok)
    return false;

  SProduct known_sp(3, EMPTY);

  smash_ok = (sp1 == known_sp) && (sp2 == known_sp);

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");
  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  return smash_ok;
}

// difference_assign(sp2)
/*!
  @verifies PPL-SPEC-001451
*/
bool
smash_product_difference_of_fixed_coordinate_states() {
  Variable A(0);
  Variable B(1);

  SProduct sp(1);
  sp.refine_with_constraint(A <= 18);
  sp.refine_with_constraint(A >= 18);

  SProduct sp1(sp);

  SProduct sp2(1);
  sp2.refine_with_congruence((A %= 19) / 20);
  sp2.refine_with_congruence((A %= 18) / 20);

  sp1.difference_assign(sp2);

  bool smash_ok = (sp1 == sp);

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");

  if (!smash_ok)
    return false;

  sp2.difference_assign(sp1);

  SProduct known_sp(1, EMPTY);

  smash_ok = (sp2 == known_sp);

  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  return smash_ok;
}

// time_elapse_assign(y)
/*!
  @verifies PPL-SPEC-001461
*/
bool
smash_product_time_elapse_preserves_remaining_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp1(3);
  sp1.refine_with_constraint(A >= 0);
  sp1.refine_with_constraint(B >= 0);
  sp1.refine_with_constraint(A + B >= 3);
  sp1.refine_with_constraint(2*A - B == 0);
  sp1.refine_with_constraint(3*A + C == 0);
  sp1.refine_with_congruence(3*A %= 0);

  SProduct sp2(3);
  sp2.refine_with_constraint(7*C == 4);
  sp2.refine_with_constraint(7*B == -1);
  sp2.refine_with_constraint(7*A == 3);

  sp1.time_elapse_assign(sp2);

  SProduct known_sp(3);
  known_sp.refine_with_constraint(5*A - 13*B - 7*C == 0);
  known_sp.refine_with_constraint(3*A + C >= 0);
  known_sp.refine_with_constraint(A + B >= 3);
  known_sp.refine_with_constraint(4*A - 3*C >= 13);
  known_sp.refine_with_congruence((65*A - B %= 0) / 7);
  known_sp.refine_with_congruence(21*A %= 0);

  bool smash_ok = (sp1 == known_sp);

  print_congruences(sp1, "*** sp1.time_elapse_assign(sp2) congruences ***");
  print_constraints(sp1, "*** sp1.time_elapse_assign(sp2) constraints ***");
  print_congruences(sp2, "*** sp2.time_elapse_assign(sp2) congruences ***");
  print_constraints(sp2, "*** sp2.time_elapse_assign(sp2) constraints ***");

  return smash_ok;
}

/*! Closure admits the missing boundary of a strict polyhedral component.
 * @verifies PPL-SPEC-001461
 */
bool
smash_product_topological_closure_closes_boundary() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_constraint(B >= 0);
  sp.refine_with_constraint(3*A + C == 0);
  sp.refine_with_constraint(2*A - B == 0);
  sp.refine_with_congruence(3*A %= 0);
  sp.refine_with_constraint(A > 0);

  if (sp.is_empty() || sp.is_topologically_closed())
    return false;

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  sp.topological_closure_assign();

  SProduct known_sp(3);
  known_sp.refine_with_constraint(B >= 0);
  known_sp.refine_with_constraint(3*A + C == 0);
  known_sp.refine_with_constraint(2*A - B == 0);
  known_sp.refine_with_congruence(3*A %= 0);
  known_sp.refine_with_constraint(A >= 0);

  bool smash_ok = sp == known_sp && sp.is_topologically_closed() && sp.OK();

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return smash_ok;
}

// widening_assign
/*!
  @verifies PPL-SPEC-001463
*/
bool
smash_product_widening_preserves_stable_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp_prev(3);
  sp_prev.refine_with_constraint(C == 0);
  sp_prev.refine_with_constraint(A - B >= 1);
  sp_prev.refine_with_constraint(A <= 2);
  sp_prev.refine_with_constraint(B >= 0);
  sp_prev.refine_with_congruence((B %= 0) / 2);
  sp_prev.refine_with_congruence(3*A %= 0);

  print_congruences(sp_prev, "*** sp_prev congruences ***");
  print_constraints(sp_prev, "*** sp_prev constraints ***");

  SProduct sp(3);
  sp.refine_with_constraint(C == 0);
  sp.refine_with_constraint(A <= 2);
  sp.refine_with_constraint(B >= 0);
  sp.refine_with_constraint(2*A - B >= 2);
  sp.refine_with_constraint(B >= 0);
  sp.refine_with_congruence(6*A %= 0);
  sp.refine_with_congruence((B %= 0) / 2);

  sp.upper_bound_assign(sp_prev);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  sp.widening_assign(sp_prev);

  SProduct known_sp(3);
  known_sp.refine_with_constraint(C == 0);
  known_sp.refine_with_constraint(A <= 2);
  known_sp.refine_with_constraint(B >= 0);
  known_sp.refine_with_congruence((B %= 0) / 2);

  bool smash_ok = (sp == known_sp);

  print_congruences(sp, "*** sp.widening_assign(sp_prev) congruences ***");
  print_constraints(sp, "*** sp.widening_assign(sp_prev) constraints ***");

  return smash_ok;
}

/*! Only constraint sharing exposes disjointness across opposite components.
 * @verifies PPL-SPEC-001438
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001444
 */
bool
disjointness_distinguishes_smash_and_constraint_reduction() {
  const Variable B(1);
  SProduct sp1(4), sp2(4);
  CProduct cp1(4), cp2(4);
  sp1.refine_with_constraint(B <= 3);
  sp1.refine_with_constraint(B >= 3);
  cp1.refine_with_constraint(B <= 3);
  cp1.refine_with_constraint(B >= 3);
  sp2.refine_with_congruence((B %= 1) / 3);
  cp2.refine_with_congruence((B %= 1) / 3);
  return !sp1.is_disjoint_from(sp2) && cp1.is_disjoint_from(cp2)
    && sp1.OK() && sp2.OK() && cp1.OK() && cp2.OK();
}

/*!
  @verifies PPL-SPEC-001448
*/
template <typename Product>
bool
refine_coupled_congruences() {
  const Variable A(0), B(1);
  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((A + B %= 0) / 2);
  cgs.insert((B %= 0) / 2);
  cgs.insert(A + B == 0);
  Product product(2);
  product.refine_with_congruences(cgs);

  Grid_Generator_System generators;
  generators.insert(grid_point(0*B));
  generators.insert(parameter(2*A - 2*B));
  const Product expected{Grid(generators)};
  return product == expected && product.OK();
}

/*! Coupled refinement keeps the even lattice on an affine line.
 * @verifies PPL-SPEC-001448
 */
bool
both_product_policies_refine_coupled_congruences() {
  return refine_coupled_congruences<SProduct>()
    && refine_coupled_congruences<CProduct>();
}

/*!
  @verifies PPL-SPEC-001448
*/
template <typename Product>
bool
recycle_coupled_congruences(bool redundant) {
  const Variable A(0), B(1);
  Product product(2);
  {
    Congruence_System donor;
    if (redundant) {
      donor.insert((B %= 0) / 2);
      donor.insert((A %= 0) / 2);
      donor.insert((A %= 0) / 1);
      donor.insert(A - B == 0);
    }
    else {
      donor.insert((A + B %= 0) / 2);
      donor.insert(A == 0);
    }
    product.add_recycled_congruences(donor);
  }

  Grid_Generator_System generators;
  generators.insert(grid_point(0*B));
  if (redundant)
    generators.insert(parameter(2*A + 2*B));
  else
    generators.insert(parameter(2*B));
  const Product expected{Grid(generators)};
  return product == expected && product.OK();
}

/*! Recycling mixed periodic/equality rows preserves the even free axis.
 * @verifies PPL-SPEC-001448
 */
bool
both_product_policies_recycle_periodic_and_equality_rows() {
  return recycle_coupled_congruences<SProduct>(false)
    && recycle_coupled_congruences<CProduct>(false);
}

/*! Redundant recycled rows preserve the even diagonal lattice.
 * @verifies PPL-SPEC-001448
 */
bool
both_product_policies_recycle_redundant_coupled_periods() {
  return recycle_coupled_congruences<SProduct>(true)
    && recycle_coupled_congruences<CProduct>(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(incompatible_residues_make_smash_product_empty);
  DO_TEST(assignment_preserves_latent_empty_smash_product);
  DO_TEST(unreduced_empty_smash_product_passes_invariant_check);
  DO_TEST(descriptor_queries_propagate_smash_product_emptiness);
  DO_TEST(construct_smash_product_from_inequality_system);
  DO_TEST(construct_smash_product_from_equality_congruences);
  DO_TEST(refine_smash_product_with_coupled_congruence_system);
  DO_TEST(empty_smash_product_is_bounded);
  DO_TEST(smash_product_reports_ambient_dimension);
  DO_TEST(smash_product_affine_dimension_tracks_equalities);
  DO_TEST(smash_product_contains_and_strictly_contains_refinements);
  DO_TEST(smash_product_intersection_combines_bounds_and_periods);
  DO_TEST(smash_product_join_combines_fixed_points);
  DO_TEST(exact_smash_product_join_propagates_empty_grid_component);
  DO_TEST(smash_product_difference_of_fixed_coordinate_states);
  DO_TEST_F8(smash_product_time_elapse_preserves_remaining_lower_bound);
  DO_TEST(smash_product_topological_closure_closes_boundary);
  DO_TEST(smash_product_widening_preserves_stable_period);
  DO_TEST(disjointness_distinguishes_smash_and_constraint_reduction);
  DO_TEST(both_product_policies_refine_coupled_congruences);
  DO_TEST(both_product_policies_recycle_periodic_and_equality_rows);
  DO_TEST(both_product_policies_recycle_redundant_coupled_periods);
END_MAIN
