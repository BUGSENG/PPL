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
/* @verifies PPL-SPEC-001433 */
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product DProduct;
/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001445
  @verifies PPL-SPEC-001446
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
  @verifies PPL-SPEC-001460
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Smash_Product SProduct;
/*!
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001445
  @verifies PPL-SPEC-001446
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
  @verifies PPL-SPEC-001460
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product CProduct;

namespace {

// relation_with a generator
/*!
  @verifies PPL-SPEC-001445
*/
bool
product_generator_relation_distinguishes_nonmember_point() {
  Variable A(0);
  Variable B(1);

  Generator pnt(point(A + B));

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 1);
  CProduct cp(2);
  cp.refine_with_constraint(A >= 1);
  cp.refine_with_constraint(A <= 1);

  bool smash_ok = Poly_Gen_Relation::subsumes() == sp.relation_with(pnt);
  bool cons_ok = Poly_Gen_Relation::subsumes() == cp.relation_with(pnt);

  if (!smash_ok) {
    print_constraints(sp, "*** sp constraints subsumes ***");
    print_congruences(sp, "*** sp congruences subsumes ***");
    return false;
  }

  if (!cons_ok) {
    print_constraints(cp, "*** cp constraints subsumes ***");
    print_congruences(cp, "*** cp congruences subsumes ***");
    return false;
  }

  sp.refine_with_congruence((A %= 0) / 2);
  cp.refine_with_congruence((A %= 0) / 2);

  smash_ok = Poly_Gen_Relation::nothing() == sp.relation_with(pnt);
  cons_ok = Poly_Gen_Relation::nothing() == cp.relation_with(pnt);

  print_constraints(sp, "*** sp constraints nothing ***");
  print_congruences(sp, "*** sp congruences nothing ***");
  print_constraints(cp, "*** cp constraints nothing ***");
  print_congruences(cp, "*** cp congruences nothing ***");

  return smash_ok && cons_ok;
}

// Empty smash product; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
empty_smash_product_has_vacuous_constraint_relations() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 1);
  sp.refine_with_congruence((A %= 2) / 0);

  bool ok = (sp.relation_with(B == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && sp.relation_with(B >= 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  print_constraints(sp, "*** sp constraints ***");
  print_congruences(sp, "*** sp congruences ***");

  return ok;
}

// Empty constraints product; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
empty_constraints_product_has_vacuous_constraint_relations() {
  Variable A(0);
  Variable B(1);

  CProduct cp(2);
  cp.refine_with_constraint(A >= 1);
  cp.refine_with_constraint(A <= 1);
  cp.refine_with_congruence((A %= 0) / 2);

  bool ok = (cp.relation_with(B == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && cp.relation_with(B >= 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  print_constraints(cp, "*** cp constraints ***");
  print_congruences(cp, "*** cp congruences ***");

  return ok;
}

// Non-empty smash product; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
nonempty_smash_product_classifies_relational_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_constraint(3*A + 3*B + C == 7);
  sp.refine_with_constraint(3*A - C >= 2);
  sp.refine_with_congruence(6*A + 3*B %= 0);

  bool ok = (sp.relation_with(A + B + C == 0)
             == Poly_Con_Relation::nothing()
             && sp.relation_with(A + B == 0)
             == Poly_Con_Relation::nothing()
             && sp.relation_with(A == 0)
             == Poly_Con_Relation::nothing()
             && sp.relation_with(Linear_Expression(0) == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && sp.relation_with(2*A + B >= 3)
             == Poly_Con_Relation::is_included()
             && sp.relation_with(3*A + 3*B + C >= 7)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && sp.relation_with(3*A - C <= 3)
             == (Poly_Con_Relation::nothing()));

  print_constraints(sp, "*** sp constraints ***");
  print_congruences(sp, "*** sp congruences ***");

  return ok;
}

// A non-empty constraints product; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
nonempty_constraints_product_classifies_relational_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(3*A + 3*B + C >= 7);
  cp.refine_with_constraint(3*A + 3*B + C <= 7);
  cp.refine_with_constraint(3*A - C >= 2);
  cp.refine_with_congruence(6*A + 3*B %= 0);

  bool ok = (cp.relation_with(A + B + C == 0)
             == Poly_Con_Relation::nothing()
             && cp.relation_with(A + B == 0)
             == Poly_Con_Relation::nothing()
             && cp.relation_with(A == 0)
             == Poly_Con_Relation::nothing()
             && cp.relation_with(Linear_Expression(0) == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && cp.relation_with(2*A + B >= 3)
             == Poly_Con_Relation::is_included()
             && cp.relation_with(3*A + 3*B + C >= 7)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::saturates())
             && cp.relation_with(3*A - C <= 3)
             == (Poly_Con_Relation::nothing()));

  print_constraints(cp, "*** cp constraints ***");
  print_congruences(cp, "*** cp congruences ***");

  return ok;
}

// Non-empty smash product; relation_with a congruence.
/*!
  @verifies PPL-SPEC-001445
*/
bool
nonempty_smash_product_classifies_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_constraint(3*A + 3*B + C == 7);
  sp.refine_with_constraint(3*A - C >= 2);
  sp.refine_with_congruence(6*A + 3*B %= 0);

  Poly_Con_Relation rel1 = sp.relation_with(A + B + C %= 0);
  Poly_Con_Relation rel2 = sp.relation_with(A + B %= 0);
  Poly_Con_Relation rel3 = sp.relation_with(A %= 0);
  Poly_Con_Relation rel4 = sp.relation_with(Linear_Expression(0) %= 0);
  Poly_Con_Relation rel5 = sp.relation_with(2*A + B %= 3);
  Poly_Con_Relation rel6 = sp.relation_with(3*A + 3*B + C %= 7);
  Poly_Con_Relation rel7 = sp.relation_with(3*A - C %= 3);
  bool ok = (rel1 == Poly_Con_Relation::nothing()
             && rel2 == Poly_Con_Relation::nothing()
             && rel3 == Poly_Con_Relation::nothing()
             && rel4 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel5 == Poly_Con_Relation::nothing()
             && rel6 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel7 == (Poly_Con_Relation::is_included()));

  nout << "sp.relation_with(A + B + C %= 0) == " << rel1 << endl;
  nout << "sp.relation_with(A + B %= 0) == " << rel2 << endl;
  nout << "sp.relation_with(A %= 0) == " << rel3 << endl;
  nout << "sp.relation_with(Linear_Expression(0) %= 0) == " << rel4 << endl;
  nout << "sp.relation_with(2*A + B %= 3) == " << rel5 << endl;
  nout << "sp.relation_with(3*A + 3*B + C %= 7) == " << rel6 << endl;
  nout << "sp.relation_with(3*A - C %= 3) == " << rel7 << endl;
  print_constraints(sp, "*** sp constraints ***");
  print_congruences(sp, "*** sp congruences ***");

  return ok;
}

// A non-empty constraints product; relation_with a congruence.
/*!
  @verifies PPL-SPEC-001445
*/
bool
nonempty_constraints_product_classifies_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(3*A + 3*B + C >= 7);
  cp.refine_with_constraint(3*A + 3*B + C <= 7);
  cp.refine_with_constraint(3*A - C >= 2);
  cp.refine_with_congruence(6*A + 3*B %= 0);

  Poly_Con_Relation rel1 = cp.relation_with(A + B + C %= 0);
  Poly_Con_Relation rel2 = cp.relation_with(A + B %= 0);
  Poly_Con_Relation rel3 = cp.relation_with(A %= 0);
  Poly_Con_Relation rel4 = cp.relation_with(Linear_Expression(0) %= 0);
  Poly_Con_Relation rel5 = cp.relation_with(2*A + B %= 3);
  Poly_Con_Relation rel6 = cp.relation_with(3*A + 3*B + C %= 7);
  Poly_Con_Relation rel7 = cp.relation_with(3*A - C %= 3);
  bool ok = (rel1 == Poly_Con_Relation::nothing()
             && rel2 == Poly_Con_Relation::nothing()
             && rel3 == Poly_Con_Relation::nothing()
             && rel4 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel5 == Poly_Con_Relation::nothing()
             && rel6 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel7 == (Poly_Con_Relation::is_included()));

  nout << "cp.relation_with(A + B + C %= 0) == " << rel1 << endl;
  nout << "cp.relation_with(A + B %= 0) == " << rel2 << endl;
  nout << "cp.relation_with(A %= 0) == " << rel3 << endl;
  nout << "cp.relation_with(Linear_Expression(0) %= 0) == " << rel4 << endl;
  nout << "cp.relation_with(2*A + B %= 3) == " << rel5 << endl;
  nout << "cp.relation_with(3*A + 3*B + C %= 7) == " << rel6 << endl;
  nout << "cp.relation_with(3*A - C %= 3) == " << rel7 << endl;
  print_constraints(cp, "*** cp constraints ***");
  print_congruences(cp, "*** cp congruences ***");

  return ok;
}

// Smash product; bounds_from_above() and bounds_from_below() when bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_product_bounds_fixed_linear_form() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 1);
  sp.refine_with_congruence((A %= 2) / 0);

  Linear_Expression le = A + B;
  bool ok = sp.bounds_from_above(le)
    && sp.bounds_from_below(le);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Constraints product; bounds_from_above() and bounds_from_below()
// when bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
  constraints_product_bounds_fixed_linear_form() {
  Variable A(0);
  Variable B(1);

  CProduct cp(2);
  cp.refine_with_constraint(A >= 1);
  cp.refine_with_constraint(A <= 1);
  cp.refine_with_congruence((A %= 0) / 2);

  Linear_Expression le = A + B;
  bool ok = cp.bounds_from_above(le)
    && cp.bounds_from_below(le);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return ok;
}

// Smash product; bounds_from_above() and bounds_from_below()
// when not bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_product_free_coordinate_leaves_form_unbounded() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 1);
  sp.refine_with_congruence((A %= 0) / 2);

  Linear_Expression le = 2*A - B;

  bool ok = !sp.bounds_from_above(le)
    && !sp.bounds_from_below(le);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Constraints product; bounds_from_above() and bounds_from_below()
// when it is not bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_product_has_no_upper_or_lower_bound_for_difference_form() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(A >= 1);
  sp.refine_with_constraint(A <= 1);
  sp.refine_with_congruence((A %= 1) / 2);

  Linear_Expression le = 2*A - B;

  bool ok = !sp.bounds_from_above(le)
    && !sp.bounds_from_below(le);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Smash product; maximize() and minimize() when bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
smash_product_extrema_follow_coupled_equality() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(A + B >= 1);
  sp.refine_with_constraint(A + B <= 1);
  sp.refine_with_congruence(B %= 0);
  sp.refine_with_congruence((3*A %= 2) / 5);

  Linear_Expression le = A + B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool ok = sp.maximize(le, max_n, max_d, max)
    && sp.minimize(le, min_n, min_d, min)
    && sp.maximize(le, max_n, max_d, max, pnt_max)
    && sp.minimize(le, min_n, min_d, min, pnt_min);

  ok = ok
    && max && min && max_n == 1 && max_d == 1 && min_n == 1 && min_d == 1
    && pnt_max == pnt_min;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Constraints product; maximize() and minimize() when bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
constraints_product_extrema_detect_later_incompatible_residue() {
  Variable A(0);
  Variable B(1);

  CProduct cp(2);
  cp.refine_with_constraint(A + B >= 1);
  cp.refine_with_constraint(A + B <= 1);
  cp.refine_with_congruence(B %= 0);

  Linear_Expression le = A + B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool ok = cp.maximize(le, max_n, max_d, max)
    && cp.minimize(le, min_n, min_d, min)
    && cp.maximize(le, max_n, max_d, max, pnt_max)
    && cp.minimize(le, min_n, min_d, min, pnt_min);

  ok = ok
    && max && min && max_n == 1 && max_d == 1 && min_n == 1 && min_d == 1
    && pnt_max == pnt_min;

  print_generator(pnt_max, "*** maximum point ***");

  if (!ok) {
    print_congruences(cp, "*** cp congruences non-empty product ***");
    print_constraints(cp, "*** cp constraints non-empty product ***");
    return false;
  }

  cp.refine_with_congruence((3*A %= 2) / 3);

  ok = !cp.maximize(le, max_n, max_d, max)
    && !cp.minimize(le, min_n, min_d, min)
    && !cp.maximize(le, max_n, max_d, max, pnt_max)
    && !cp.minimize(le, min_n, min_d, min, pnt_min);

  print_congruences(cp, "*** cp congruences empty product ***");
  print_constraints(cp, "*** cp constraints empty product ***");

  return ok;
}

// Smash and constraints product; maximize() and minimize()
// when not bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
both_product_policies_reject_unbounded_objective() {
  Variable A(0);
  Variable B(1);

  SProduct sp(2);
  sp.refine_with_constraint(B >= 1);
  sp.refine_with_constraint(B <= 2);
  sp.refine_with_congruence((B %= 3) / 5);

  CProduct cp(2);
  cp.refine_with_constraint(B >= 1);
  cp.refine_with_constraint(B <= 2);
  cp.refine_with_congruence((B %= 3) / 5);

  Linear_Expression le = 2*A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool smash_ok = !sp.maximize(le, max_n, max_d, max)
    && !sp.minimize(le, min_n, min_d, min)
    && !sp.maximize(le, max_n, max_d, max, pnt_max)
    && !sp.minimize(le, min_n, min_d, min, pnt_min);

  bool cons_ok = !cp.maximize(le, max_n, max_d, max)
    && !cp.minimize(le, min_n, min_d, min)
    && !cp.maximize(le, max_n, max_d, max, pnt_max)
    && !cp.minimize(le, min_n, min_d, min, pnt_min);

  print_constraints(sp, "*** sp constraints ***");
  print_constraints(sp, "*** sp constraints ***");
  print_congruences(cp, "*** cp congruences ***");
  print_congruences(cp, "*** cp congruences ***");

  return smash_ok && cons_ok;
}

// Smash product; bounded_affine_image/3
/*!
  @verifies PPL-SPEC-001456
*/
bool
smash_product_bounded_affine_image_preserves_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_congruence((A ==  0) / 0);
  sp.refine_with_congruence((B ==  0) / 0);
  sp.refine_with_congruence((C == -2) / 0);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  sp.bounded_affine_image(A, 7-B, B+3);

  SProduct known_sp(3);
  known_sp.refine_with_constraint(C == -2);
  known_sp.refine_with_constraint(B == 0);
  known_sp.refine_with_constraint(A <= 3);
  known_sp.refine_with_constraint(A + B >= 7);

  bool ok = (sp == known_sp);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Constraints product; bounded_affine_image/3.
/*!
  @verifies PPL-SPEC-001456
*/
bool
constraints_product_bounded_affine_image_preserves_sum_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(A >=  0);
  cp.refine_with_constraint(A <=  0);
  cp.refine_with_constraint(B >=  0);
  cp.refine_with_constraint(B <=  0);
  cp.refine_with_congruence((C == -2) / 0);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  cp.bounded_affine_image(A, 7-B, B+3);

  CProduct known_cp(3);
  known_cp.refine_with_constraint(C == -2);
  known_cp.refine_with_constraint(B == 0);
  known_cp.refine_with_constraint(A <= 3);
  known_cp.refine_with_constraint(A + B >= 7);

  bool ok = (cp == known_cp);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return ok;
}

// Smash product; bounded_affine_preimage/3.
/*!
  @verifies PPL-SPEC-001457
*/
bool
smash_product_bounded_affine_preimage_preserves_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  SProduct sp(3);
  sp.refine_with_congruence((A ==  0) / 0);
  sp.refine_with_congruence((B ==  0) / 0);
  sp.refine_with_congruence((C == -2) / 0);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  sp.bounded_affine_preimage(A, 7-B, B+3);

  Constraint_System cs;
  cs.insert(C == -2);
  cs.insert(B == 0);
  cs.insert(C >= 3);

  SProduct known_sp(3);
  known_sp.refine_with_constraints(cs);

  bool ok = (sp == known_sp);

  print_congruences(sp, "*** sp congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  return ok;
}

// Constraints product; bounded_affine_preimage/3.
/*!
  @verifies PPL-SPEC-001457
*/
bool
constraints_product_bounded_affine_preimage_preserves_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  CProduct cp(3);
  cp.refine_with_constraint(A >=  0);
  cp.refine_with_constraint(A <=  0);
  cp.refine_with_constraint(B >=  0);
  cp.refine_with_constraint(B <=  0);
  cp.refine_with_congruence((C == -2) / 0);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  cp.bounded_affine_preimage(A, 7-B, B+3);

  Constraint_System cs;
  cs.insert(C == -2);
  cs.insert(B == 0);
  cs.insert(C >= 3);

  CProduct known_cp(3);
  known_cp.refine_with_constraints(cs);

  bool ok = (cp == known_cp);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return ok;
}

// concatenate_assign()
/*!
  @verifies PPL-SPEC-001460
*/
bool
smash_concatenation_propagates_unreduced_empty_operand() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  SProduct sp1(2);
  sp1.refine_with_constraint(A >= 0);
  sp1.refine_with_congruence((A %= 0) / 2);

  // Make sure sp1 is reduced;
  (void) sp1.is_topologically_closed();

  SProduct sp2(2);
  // Make sure sp2 is not reduced;
  sp2.refine_with_constraint(A <= 1);
  sp2.refine_with_constraint(A >= 2);
  sp2.refine_with_constraint(B >= 0);

  sp1.concatenate_assign(sp2);

  SProduct known_sp(4, EMPTY);

  bool ok = (sp1 == known_sp) && sp1.OK();

  print_congruences(sp1, "*** sp1 congruences ***");
  print_constraints(sp1, "*** sp1 constraints ***");
  print_congruences(sp2, "*** sp2 congruences ***");
  print_constraints(sp2, "*** sp2 constraints ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001460
*/
bool
constraints_concatenation_handles_unreduced_operand() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  CProduct cp1(2);
  cp1.refine_with_constraint(A >= 0);
  cp1.refine_with_congruence((A %= 0) / 2);

  // Make sure cp1 is reduced;
  (void) cp1.is_topologically_closed();

  CProduct cp2(2);
  // Make sure cp2 is not reduced;
  cp2.refine_with_constraint(A <= 1);
  cp2.refine_with_constraint(A >= 1);
  cp2.refine_with_constraint(B >= 0);

  cp1.concatenate_assign(cp2);

  CProduct known_cp(4);
  known_cp.refine_with_constraint(A >= 0);
  known_cp.refine_with_congruence((A %= 0) / 2);
  known_cp.refine_with_constraint(C == 1);
  known_cp.refine_with_constraint(D >= 0);

  bool ok = (cp1 == known_cp) && cp1.OK();

  print_congruences(cp1, "*** cp1 congruences ***");
  print_constraints(cp1, "*** cp1 constraints ***");
  print_congruences(cp2, "*** cp2 congruences ***");
  print_constraints(cp2, "*** cp2 constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_generator_relation_distinguishes_nonmember_point);
  DO_TEST(empty_smash_product_has_vacuous_constraint_relations);
  DO_TEST(empty_constraints_product_has_vacuous_constraint_relations);
  DO_TEST(nonempty_smash_product_classifies_relational_constraints);
  DO_TEST(nonempty_constraints_product_classifies_relational_constraints);
  DO_TEST(nonempty_smash_product_classifies_congruences);
  DO_TEST(nonempty_constraints_product_classifies_congruences);
  DO_TEST(smash_product_bounds_fixed_linear_form);
  DO_TEST(constraints_product_bounds_fixed_linear_form);
  DO_TEST(smash_product_free_coordinate_leaves_form_unbounded);
  DO_TEST(smash_product_has_no_upper_or_lower_bound_for_difference_form);
  DO_TEST(smash_product_extrema_follow_coupled_equality);
  DO_TEST(constraints_product_extrema_detect_later_incompatible_residue);
  DO_TEST(both_product_policies_reject_unbounded_objective);
  DO_TEST(smash_product_bounded_affine_image_preserves_sum_bound);
  DO_TEST(constraints_product_bounded_affine_image_preserves_sum_bound);
  DO_TEST(smash_product_bounded_affine_preimage_preserves_frame);
  DO_TEST(constraints_product_bounded_affine_preimage_preserves_frame);
  DO_TEST(smash_concatenation_propagates_unreduced_empty_operand);
  DO_TEST(constraints_concatenation_handles_unreduced_operand);
END_MAIN
