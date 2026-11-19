/* Test Partially_Reduced_Product<>.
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
#include "partially_reduced_product_test.hh"

using namespace Parma_Polyhedra_Library::IO_Operators;

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron Poly;
/* @verifies PPL-SPEC-001433 */
typedef Poly DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001434
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Smash_Product SProduct;
/*!
  @verifies PPL-SPEC-001434
  @verifies PPL-SPEC-001447
  @verifies PPL-SPEC-001449
  @verifies PPL-SPEC-001450
  @verifies PPL-SPEC-001451
  @verifies PPL-SPEC-001461
  @verifies PPL-SPEC-001463
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product CProduct;

namespace {

// The following cases exercise the Smash_Product domains.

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

// The following cases exercise the Constraints_Product domain.

// space_dimension()
/*!
  @verifies PPL-SPEC-001434
*/
bool
constraints_product_reports_ambient_dimension() {
  Variable A(0);
  Variable E(4);

  Constraint_System cs;
  cs.insert(A + E <= 9);
  cs.insert(A + E >= 9);

  CProduct cp(5);
  cp.refine_with_constraints(cs);

  bool cons_ok = (cp.space_dimension() == 5);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return cons_ok;
}

// affine_dimension()
/*!
  @verifies PPL-SPEC-001434
*/
bool
constraints_product_affine_dimension_tracks_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(A - C <= 9);
  cp.refine_with_constraint(A - C >= 9);
  cp.refine_with_constraint(B >= 2);

  bool cons_ok = cp.space_dimension() == 3;
  cons_ok = cons_ok && cp.affine_dimension() == 2;

  if (cons_ok) {
    cp.refine_with_constraint(A - B >= 4);
    cp.refine_with_constraint(A - B <= 4);

    cons_ok = cons_ok && cp.affine_dimension() == 1;
  }

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return cons_ok;
}

// contains()
/*!
  @verifies PPL-SPEC-001447
*/
bool
constraints_product_contains_and_strictly_contains_refinements() {
  Variable A(0);

  CProduct cp1(1);
  cp1.refine_with_constraint(A <= 3);
  cp1.refine_with_congruence((A %= 1) / 2);

  CProduct cp2(1);
  cp2.refine_with_constraint(A <= 2);
  cp2.refine_with_constraint(A >= 2);
  cp2.refine_with_congruence((A %= 1) / 4);

  bool cons_ok1 = cp1.contains(cp2) && cp1.strictly_contains(cp2);

  print_constraints(cp1, "*** cp1 constraints ***");
  print_congruences(cp1, "*** cp1 congruences ***");

  if (!cons_ok1)
    return cons_ok1;

  CProduct cp3(1);
  cp3.refine_with_constraint(A <= 3);
  cp3.refine_with_congruence((A %= 1) / 0);

  CProduct cp4(1);
  cp4.refine_with_constraint(A == 1);

  bool cons_ok2 = cp3.contains(cp4) && !cp3.strictly_contains(cp4);

  print_constraints(cp3, "*** cp3 constraints ***");
  print_congruences(cp3, "*** cp3 congruences ***");

  if (!cons_ok2)
    return cons_ok2;

  CProduct cp5(1);
  cp5.refine_with_constraint(A <= 3);
  cp5.refine_with_constraint(A >= 4);
  cp5.refine_with_congruence((A %= 1) / 2);
  cp5.refine_with_congruence((A %= 0) / 2);

  CProduct cp6(1, EMPTY);

  bool cons_ok3 = cp5.contains(cp6) && !cp5.strictly_contains(cp6);

  print_constraints(cp5, "*** cp5 constraints ***");
  print_congruences(cp5, "*** cp5 congruences ***");

  return cons_ok3;
}

// intersection_assign()
/*!
  @verifies PPL-SPEC-001449
*/
bool
constraints_product_intersection_combines_bounds_and_periods() {
  Variable A(0);
  Variable B(1);

  CProduct cp1(3);
  cp1.refine_with_constraint(A >= 0);
  cp1.refine_with_congruence((A %= 0) / 2);

  CProduct cp2(3);
  cp2.refine_with_constraint(A <= 0);
  cp2.refine_with_congruence((A %= 0) / 2);

  cp1.intersection_assign(cp2);

  CProduct known_cp(3);
  known_cp.refine_with_constraint(A == 0);
  known_cp.refine_with_congruence((A %= 0) / 2);

  bool cons_ok1 = (cp1 == known_cp);
  if (!cons_ok1) {
    print_congruences(cp1, "*** cp1 congruences ***");
    print_constraints(cp1, "*** cp1 constraints ***");
    print_congruences(cp2, "*** cp2 congruences ***");
    print_constraints(cp2, "*** cp2 constraints ***");
    return cons_ok1;
  }

  cp2.refine_with_constraint(A >= 1);
  cp1.intersection_assign(cp2);

  known_cp.refine_with_constraint(A == 1);

  bool cons_ok2 = (cp1 == known_cp);

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");
  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok2;
}

// upper_bound_assign(cp2)
/*!
  @verifies PPL-SPEC-001450
*/
bool
constraints_product_join_combines_fixed_points() {
  Variable A(0);

  CProduct cp(1);
  cp.refine_with_constraint(A <= 18);
  cp.refine_with_constraint(A >= 18);

  CProduct cp1(cp);

  CProduct cp2(1);
  cp2.refine_with_congruence((A %= 18) / 20);

  cp1.upper_bound_assign(cp2);

  CProduct known_cp(1);
  known_cp.refine_with_congruence((A %= 18) / 20);

  bool cons_ok = (cp1 == known_cp);

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");

  if (!cons_ok) {
    return false;
  }

  cp2.upper_bound_assign(cp1);

  cons_ok = (cp2 == known_cp);

  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok;
}

// upper_bound_assign_if_exact()
/*!
  @verifies PPL-SPEC-001450
*/
bool
exact_constraints_product_join_respects_reduction() {
  Variable A(0);
  Variable B(1);

  CProduct cp(3);
  cp.refine_with_congruence((A %= 0) / 2);
  cp.refine_with_congruence((B %= 0) / 2);

  CProduct cp1(cp);

  CProduct cp2(3);
  cp2.refine_with_congruence((A %= 1) / 3);
  cp2.refine_with_congruence((B %= 1) / 3);

  bool cons_ok = (!cp1.upper_bound_assign_if_exact(cp2)
                   && !cp2.upper_bound_assign_if_exact(cp1));

  if (!cons_ok) {
    print_congruences(cp1, "*** cp1 congruences ub exact ***");
    print_constraints(cp1, "*** cp1 constraints ub exact ***");
    print_congruences(cp2, "*** cp2 congruences ub exact ***");
    print_constraints(cp2, "*** cp2 constraints ub exact ***");
    return false;
  }

  cons_ok = (cp == cp1);

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");
  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  if (!cons_ok)
    return false;

  cp1.refine_with_congruence((B %= 1) / 2);

  cp2.refine_with_constraint(B >= 1);
  cp2.refine_with_constraint(B <= 1);

  cons_ok = cp1.upper_bound_assign_if_exact(cp2)
   && cp2.upper_bound_assign_if_exact(cp1);

  if (!cons_ok)
    return false;

  CProduct known_cp(3);
  known_cp.refine_with_congruence((B %= 1) / 0);
  known_cp.refine_with_congruence((A %= 1) / 3);

  cons_ok = (cp1 == known_cp) && (cp2 == known_cp);

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");
  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok;
}

// difference_assign(cp2)
/*!
  @verifies PPL-SPEC-001451
*/
bool
constraints_product_difference_of_fixed_coordinate_states() {
  Variable A(0);
  Variable B(1);

  CProduct cp(1);
  cp.refine_with_constraint(A <= 18);
  cp.refine_with_constraint(A >= 18);

  CProduct cp1(cp);

  CProduct cp2(1);
  cp2.refine_with_congruence((A %= 18) / 20);

  cp1.difference_assign(cp2);

  bool cons_ok = cp1.is_empty();

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");

  if (!cons_ok)
    return false;

  cp2.difference_assign(cp1);

  CProduct known_cp(1);
  known_cp.refine_with_congruence((A %= 18) / 20);

  cons_ok = (cp2 == known_cp);

  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok;
}

// time_elapse_assign(y)
/*!
  @verifies PPL-SPEC-001461
*/
bool
constraints_product_time_elapse_preserves_remaining_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp1(3);
  cp1.refine_with_constraint(A >= 0);
  cp1.refine_with_constraint(B >= 0);
  cp1.refine_with_constraint(A + B >= 3);
  cp1.refine_with_constraint(2*A - B == 0);
  cp1.refine_with_constraint(3*A + C == 0);
  cp1.refine_with_congruence(3*A %= 0);

  CProduct cp2(3);
  cp2.refine_with_constraint(7*C == 4);
  cp2.refine_with_constraint(7*B == -1);
  cp2.refine_with_constraint(7*A == 3);

  cp1.time_elapse_assign(cp2);

  CProduct known_cp(3);
  known_cp.refine_with_constraint(5*A - 13*B - 7*C == 0);
  known_cp.refine_with_constraint(3*A + C >= 0);
  known_cp.refine_with_constraint(A + B >= 3);
  known_cp.refine_with_constraint(4*A - 3*C >= 13);
  known_cp.refine_with_congruence((65*A - B %= 0) / 7);
  known_cp.refine_with_congruence(21*A %= 0);

  bool cons_ok = (cp1 == known_cp);

  print_congruences(cp1, "*** cp1.time_elapse_assign(cp2) congruences ***");
  print_constraints(cp1, "*** cp1.time_elapse_assign(cp2) constraints ***");
  print_congruences(cp2, "*** cp2.time_elapse_assign(cp2) congruences ***");
  print_constraints(cp2, "*** cp2.time_elapse_assign(cp2) constraints ***");

  return cons_ok;
}

// topological_closure_assign
/*!
  @verifies PPL-SPEC-001461
*/
bool
constraints_product_topological_closure_closes_boundary() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(B >= 0);
  cp.refine_with_constraint(3*A + C == 0);
  cp.refine_with_constraint(2*A - B == 0);
  cp.refine_with_congruence(3*A %= 0);
  cp.refine_with_constraint(A > 0);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  cp.topological_closure_assign();

  CProduct known_cp(3);
  known_cp.refine_with_constraint(B >= 0);
  known_cp.refine_with_constraint(3*A + C == 0);
  known_cp.refine_with_constraint(2*A - B == 0);
  known_cp.refine_with_congruence(3*A %= 0);
  known_cp.refine_with_constraint(A >= 0);

  bool cons_ok = (cp == known_cp);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return cons_ok;
}

// widening_assign
/*!
  @verifies PPL-SPEC-001463
*/
bool
constraints_product_widening_preserves_stable_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp_prev(3);
  cp_prev.refine_with_constraint(C == 0);
  cp_prev.refine_with_constraint(A - B >= 1);
  cp_prev.refine_with_constraint(A <= 2);
  cp_prev.refine_with_constraint(B >= 0);
  cp_prev.refine_with_congruence((B %= 0) / 2);
  cp_prev.refine_with_congruence(3*A %= 0);

  print_congruences(cp_prev, "*** cp_prev congruences ***");
  print_constraints(cp_prev, "*** cp_prev constraints ***");

  CProduct cp(3);
  cp.refine_with_constraint(C == 0);
  cp.refine_with_constraint(A <= 2);
  cp.refine_with_constraint(B >= 0);
  cp.refine_with_constraint(2*A - B >= 2);
  cp.refine_with_constraint(B >= 0);
  cp.refine_with_congruence(6*A %= 0);
  cp.refine_with_congruence((B %= 0) / 2);

  cp.upper_bound_assign(cp_prev);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  cp.widening_assign(cp_prev);

  CProduct known_cp(3);
  known_cp.refine_with_constraint(C == 0);
  known_cp.refine_with_constraint(A <= 2);
  known_cp.refine_with_constraint(B >= 0);
  known_cp.refine_with_congruence((B %= 0) / 2);

  bool cons_ok = (cp == known_cp);

  print_congruences(cp, "*** cp.widening_assign(cp_prev) congruences ***");
  print_constraints(cp, "*** cp.widening_assign(cp_prev) constraints ***");

  return cons_ok;
}

// time_elapse_assign(y) where the initial products are not reduced
// and only one component of the second product is empty.
/*!
  @verifies PPL-SPEC-001461
*/
bool
time_elapse_reduces_empty_rate_component_before_operation() {
  Variable A(0);

  CProduct cp1(1);
  cp1.refine_with_constraint(A == A);

  CProduct cp2(1);
  cp2.refine_with_constraint(A >= 1);
  cp2.refine_with_constraint(A <= 0);

  cp1.time_elapse_assign(cp2);

  CProduct known_cp(1, EMPTY);

  bool cons_ok = cp1.OK() && (cp1 == known_cp);

  print_congruences(cp1, "*** cp1.time_elapse_assign(cp2) congruences ***");
  print_constraints(cp1, "*** cp1.time_elapse_assign(cp2) constraints ***");

  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok;
}

// time_elapse_assign(y) where the initial products are not reduced
// and the second product has non-intersecting single point components.
/*!
  @verifies PPL-SPEC-001450
*/
bool
time_elapse_handles_disjoint_point_rate_components() {
  Variable A(0);

  CProduct cp1(1);

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");

  Grid gr(1);
  gr.refine_with_congruence((A %= 0)/ 2);

  CProduct cp2(gr);

  cp2.refine_with_constraint(A >= 1);
  cp2.refine_with_constraint(A <= 1);

  cp1.time_elapse_assign(cp2);

  CProduct known_cp(1, EMPTY);

  bool cons_ok = cp1.OK() && (cp1 == known_cp);

  print_congruences(cp1, "*** cp1.time_elapse_assign(cp2) congruences ***");
  print_constraints(cp1, "*** cp1.time_elapse_assign(cp2) constraints ***");

  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return cons_ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(smash_product_reports_ambient_dimension);
  DO_TEST(constraints_product_reports_ambient_dimension);
  DO_TEST(constraints_product_affine_dimension_tracks_equalities);
  DO_TEST(constraints_product_contains_and_strictly_contains_refinements);
  DO_TEST(constraints_product_intersection_combines_bounds_and_periods);
  DO_TEST(constraints_product_join_combines_fixed_points);
  DO_TEST(exact_constraints_product_join_respects_reduction);
  DO_TEST(constraints_product_difference_of_fixed_coordinate_states);
  DO_TEST_F8(constraints_product_time_elapse_preserves_remaining_lower_bound);
  DO_TEST(constraints_product_topological_closure_closes_boundary);
  DO_TEST(constraints_product_widening_preserves_stable_period);
  DO_TEST(time_elapse_reduces_empty_rate_component_before_operation);
  DO_TEST(time_elapse_handles_disjoint_point_rate_components);
END_MAIN
