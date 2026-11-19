/* Test Grid::congruences().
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

#ifndef REVERSED_TESTS
#define PH_IS_FIRST
#endif

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron Poly;
/* @verifies PPL-SPEC-001433 */
typedef Poly DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001445
  @verifies PPL-SPEC-001448
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// refine_with_constraints
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_coordinate_bound_and_equality() {

  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B == 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_constraints(cs);

  Product known_dp(2);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_constraint(B == 0);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_constraints
/*!
  @verifies PPL-SPEC-001445
*/
bool
refine_direct_product_with_relational_upper_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_constraints(cs);

  Product known_dp(2);
  known_dp.refine_with_constraint(A + B <= 0);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_constraints
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_sum_equality_and_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A + B == 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_constraints(cs);
  bool ok = !dp.is_empty();

  Product known_dp(2);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_constraint(A + B == 0);

  ok = ok && (dp == known_dp);

  return ok;
}

// refine_with_constraints
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_difference_equality_and_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(A - B == 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_constraints(cs);
  bool ok = !dp.is_empty();

  Product known_dp(2);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_constraint(A - B == 0);

  ok = ok && (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_even_coordinate_and_fixed_coordinate() {

  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B == 0) / 2);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_congruences(cgs);

  Product known_dp(2);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_congruence((B == 0) / 2);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_period_and_sum_equality() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert(A + B == 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_congruences(cgs);
  bool ok = !dp.is_empty();

  Product known_dp(2);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_constraint(A + B == 0);

  ok = ok && (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_coupled_period() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_congruences(cgs);

  Product known_dp(2);
  known_dp.refine_with_congruence((A + B %= 0) / 2);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
  @verifies PPL-SPEC-001448
*/
bool
refine_direct_product_with_period_and_difference_equality() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((B %= 0) / 2);
  cgs.insert(A - B == 0);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_congruences(cgs);
  bool ok = !dp.is_empty();

  Product known_dp(2);
  known_dp.refine_with_congruence((B %= 0) / 2);
  known_dp.refine_with_constraint(A - B == 0);

  ok = ok &&(dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// relation_with a generator
/*!
  @verifies PPL-SPEC-001445
*/
bool
universe_direct_product_subsumes_generator() {
  Variable A(0);
  Variable B(1);

  Generator pnt(point(A + B));

  Product dp(2);

  bool ok = Poly_Gen_Relation::subsumes() == dp.relation_with(pnt);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// relation_with a constraint
/*!
  @verifies PPL-SPEC-001445
*/
bool
universe_direct_product_constraint_relation_is_conservative() {
  Variable A(0);
  Variable B(1);

  Constraint c(A == 2);

  Product dp(2);

  bool ok = Poly_Con_Relation::nothing() == dp.relation_with(c);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// Empty product; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
incompatible_component_equalities_constraint_relations() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_congruence((A %= 2) / 0);

  bool ok = (dp.relation_with(B == 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates())
             && dp.relation_with(B >= 0)
             == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// A product in 3D; relation_with a constraint.
/*!
  @verifies PPL-SPEC-001445
*/
bool
three_dimensional_direct_product_constraint_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(3*A + 3*B + C == 7);
  dp.refine_with_constraint(3*A - C >= 2);
  dp.refine_with_congruence(6*A + 3*B %= 0);

  Poly_Con_Relation rel1 = dp.domain1().relation_with(2*A + B >= 3);
  Poly_Con_Relation rel2 = dp.domain2().relation_with(2*A + B >= 3);
#ifdef PH_IS_FIRST
  bool okdp1 = (rel1 == Poly_Con_Relation::is_included());
  bool okdp2 = (rel2 == Poly_Con_Relation::strictly_intersects());
#else
  bool okdp1 = (rel1 == Poly_Con_Relation::strictly_intersects());
  bool okdp2 = (rel2 == Poly_Con_Relation::is_included());
#endif

  if (!okdp1 || !okdp2) {
    nout << "dp.domain1().relation_with(2*A + B >= 3) == " << rel1 << endl;
    nout << "dp.domain2().relation_with(2*A + B >= 3) == " << rel2 << endl;
    print_constraints(dp, "*** dp constraints ***");
    print_congruences(dp, "*** dp congruences ***");
    return false;
  }

  Poly_Con_Relation rel3 = dp.relation_with(A + B + C == 0);
  Poly_Con_Relation rel4 = dp.relation_with(A + B == 0);
  Poly_Con_Relation rel5 = dp.relation_with(A == 0);
  Poly_Con_Relation rel6 = dp.relation_with(Linear_Expression(0) == 0);
  Poly_Con_Relation rel7 = dp.relation_with(2*A + B >= 3);
  Poly_Con_Relation rel8 = dp.relation_with(3*A + 3*B + C >= 7);
  bool ok = (rel3 == Poly_Con_Relation::nothing()
             && rel4 == Poly_Con_Relation::nothing()
             && rel5 == Poly_Con_Relation::nothing()
             && rel6 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel7 == Poly_Con_Relation::is_included()
             && rel8 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates()));

  nout << "dp.relation_with(A + B + C %= 0) == " << rel3 << endl;
  nout << "dp.relation_with(A + B %= 0) == " << rel4 << endl;
  nout << "dp.relation_with(A %= 0) == " << rel5 << endl;
  nout << "dp.relation_with(Linear_Expression(0) %= 0) == " << rel6 << endl;
  nout << "dp.relation_with(2*A + B %= 3) == " << rel7 << endl;
  nout << "dp.relation_with(3*A + 3*B + C %= 7) == " << rel8 << endl;
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");
  return ok;
}

// A product where the components strictly intersect the constraint.
/*!
  @verifies PPL-SPEC-001448
*/
bool
strict_component_constraint_intersections_remain_conservative() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(C == 0);
  dp.refine_with_congruence(6*A + 3*B %= 0);

  Poly_Con_Relation rel1 = dp.domain1().relation_with(2*A + B >= 3);
  Poly_Con_Relation rel2 = dp.domain2().relation_with(2*A + B >= 3);
  bool okdp1 = (rel1 == Poly_Con_Relation::strictly_intersects());
  bool okdp2 = (rel2 == Poly_Con_Relation::strictly_intersects());

  if (!okdp1 || !okdp2) {
    nout << "dp.domain1().relation_with(2*A + B >= 3) == " << rel1 << endl;
    nout << "dp.domain2().relation_with(2*A + B >= 3) == " << rel2 << endl;
    print_constraints(dp, "*** dp constraints ***");
    print_congruences(dp, "*** dp congruences ***");
    return false;
  }

  Poly_Con_Relation rel3 = dp.relation_with(2*A + B >= 3);
  bool ok = (rel3 == Poly_Con_Relation::nothing());

  nout << "dp.relation_with(2*A + B >= 3) == " << rel3 << endl;
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// relation_with a congruence
/*!
  @verifies PPL-SPEC-001445
*/
bool
universe_direct_product_congruence_relation_is_conservative() {
  Variable A(0);
  Variable B(1);

  Congruence cg(A %= 2);

  Product dp(2);

  Poly_Con_Relation rel = dp.relation_with(cg);
  bool ok = Poly_Con_Relation::nothing() == rel;

  nout << "dp.relation_with(A %= 2) == " << rel << endl;
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// Empty product; relation_with a congruence.
/*!
  @verifies PPL-SPEC-001445
*/
bool
incompatible_component_equalities_congruence_relations() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_congruence((A %= 2) / 0);

  Poly_Con_Relation rel = dp.relation_with(B %= 0);
  bool ok = (rel == (Poly_Con_Relation::is_included()
                 && Poly_Con_Relation::is_disjoint()
                 && Poly_Con_Relation::saturates()));

  nout << "dp.relation_with(B %= 0) == " << rel << endl;
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// A product in 3D; relation_with a congruence.
/*!
  @verifies PPL-SPEC-001445
*/
bool
three_dimensional_direct_product_congruence_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(3*A + 3*B + C == 7);
  dp.refine_with_constraint(3*A - C >= 2);
  dp.refine_with_congruence((2*A + B %= 0) / 2);

  Poly_Con_Relation rel1 = dp.domain1().relation_with(2*A + B %= 3);
  Poly_Con_Relation rel2 = dp.domain2().relation_with(2*A + B %= 3);
#ifdef PH_IS_FIRST
  bool okdp1 = (rel1 == Poly_Con_Relation::strictly_intersects());
  bool okdp2 = (rel2 == Poly_Con_Relation::is_included());
#else
  bool okdp1 = (rel2 == Poly_Con_Relation::strictly_intersects());
  bool okdp2 = (rel1 == Poly_Con_Relation::is_included());
#endif

  if (!okdp2 || !okdp1) {
    nout << "dp.domain1().relation_with(2*A + B %= 3) == " << rel1 << endl;
    nout << "dp.domain2().relation_with(2*A + B %= 3) == " << rel2 << endl;
    print_constraints(dp, "*** dp constraints ***");
    print_congruences(dp, "*** dp congruences ***");
    return false;
  }

  Poly_Con_Relation rel3 = dp.relation_with(A + B + C %= 0);
  Poly_Con_Relation rel4 = dp.relation_with(A + B %= 0);
  Poly_Con_Relation rel5 = dp.relation_with(A %= 0);
  Poly_Con_Relation rel6 = dp.relation_with(Linear_Expression(0) %= 0);
  Poly_Con_Relation rel7 = dp.relation_with(2*A + B %= 3);
  Poly_Con_Relation rel8 = dp.relation_with(3*A + 3*B + C %= 7);
  bool ok = (rel3 == Poly_Con_Relation::nothing()
             && rel4 == Poly_Con_Relation::nothing()
             && rel5 == Poly_Con_Relation::nothing()
             && rel6 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates())
             && rel7 == Poly_Con_Relation::is_included()
             && rel8 == (Poly_Con_Relation::is_included()
                         && Poly_Con_Relation::saturates()));

  nout << "dp.relation_with(A + B + C %= 0) == " << rel3 << endl;
  nout << "dp.relation_with(A + B %= 0) == " << rel4 << endl;
  nout << "dp.relation_with(A %= 0) == " << rel5 << endl;
  nout << "dp.relation_with(Linear_Expression(0) %= 0) == " << rel6 << endl;
  nout << "dp.relation_with(2*A + B %= 3) == " << rel7 << endl;
  nout << "dp.relation_with(3*A + 3*B + C %= 7) == " << rel8 << endl;
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// A product where the components strictly intersect the congruence.
/*!
  @verifies PPL-SPEC-001448
*/
bool
strict_component_congruence_intersections_remain_conservative() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(C == 0);
  dp.refine_with_congruence(6*A + 3*B %= 0);

  bool okdp1 = (dp.domain1().relation_with(2*A + B %= 3)
                == Poly_Con_Relation::strictly_intersects());

  bool okdp2 = (dp.domain2().relation_with(2*A + B %= 3)
               == Poly_Con_Relation::strictly_intersects());

  Poly_Con_Relation rel = dp.relation_with(2*A + B %= 3);
  bool ok = (okdp1 && okdp2
             && rel == Poly_Con_Relation::nothing());

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");
  nout << "dp.relation_with(2*A + B %= 3) == " << rel << endl;

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(refine_direct_product_with_coordinate_bound_and_equality);
  DO_TEST(refine_direct_product_with_relational_upper_bound);
  DO_TEST(refine_direct_product_with_sum_equality_and_lower_bound);
  DO_TEST(refine_direct_product_with_difference_equality_and_lower_bound);
  DO_TEST(refine_direct_product_with_even_coordinate_and_fixed_coordinate);
  DO_TEST(refine_direct_product_with_period_and_sum_equality);
  DO_TEST(refine_direct_product_with_coupled_period);
  DO_TEST(refine_direct_product_with_period_and_difference_equality);
  DO_TEST(universe_direct_product_subsumes_generator);
  DO_TEST(universe_direct_product_constraint_relation_is_conservative);
  DO_TEST(incompatible_component_equalities_constraint_relations);
  DO_TEST(three_dimensional_direct_product_constraint_relations);
  DO_TEST(strict_component_constraint_intersections_remain_conservative);
  DO_TEST(universe_direct_product_congruence_relation_is_conservative);
  DO_TEST(incompatible_component_equalities_congruence_relations);
  DO_TEST(three_dimensional_direct_product_congruence_relations);
  DO_TEST(strict_component_congruence_intersections_remain_conservative);
END_MAIN
