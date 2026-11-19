/* Test relation_with().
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
  @verifies PPL-SPEC-001445
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// relation_with a generator
/*!
 * @verifies PPL-SPEC-001445
 */
bool
universe_product_subsumes_generator() {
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
 * @verifies PPL-SPEC-001445
 */
bool
universe_product_constraint_relation_is_conservative() {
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
 * @verifies PPL-SPEC-001445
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
 * @verifies PPL-SPEC-001445
 */
bool
three_dimensional_product_constraint_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(3*A + 3*B + C == 7);
  dp.refine_with_constraint(3*A - C >= 2);
  dp.refine_with_congruence(6*A + 3*B %= 0);

  Poly_Con_Relation rel1 = dp.domain1().relation_with(2*A + B >= 3);
  Poly_Con_Relation rel2 = dp.domain2().relation_with(2*A + B >= 3);
  bool okdp1 = (rel1 == Poly_Con_Relation::strictly_intersects());
  bool okdp2 = (rel2 == Poly_Con_Relation::is_included());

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
 * @verifies PPL-SPEC-001445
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
 * @verifies PPL-SPEC-001445
 */
bool
universe_product_congruence_relation_is_conservative() {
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
 * @verifies PPL-SPEC-001445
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
 * @verifies PPL-SPEC-001445
 */
bool
three_dimensional_product_congruence_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(3*A + 3*B + C == 7);
  dp.refine_with_constraint(3*A - C >= 2);
  dp.refine_with_congruence((2*A + B %= 0) / 2);

  Poly_Con_Relation rel1 = dp.domain1().relation_with(2*A + B %= 3);
  Poly_Con_Relation rel2 = dp.domain2().relation_with(2*A + B %= 3);
  bool okdp1 = (rel1 == Poly_Con_Relation::is_included());
  bool okdp2 = (rel2 == Poly_Con_Relation::strictly_intersects());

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
 * @verifies PPL-SPEC-001445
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

// The literal component relations distinguish the two rejection sources.
/*!
  @verifies PPL-SPEC-001445
*/
bool
check_generator_certificate(const Product& product, const Generator& generator,
                            const Poly_Gen_Relation& grid_relation,
                            const Poly_Gen_Relation& poly_relation,
                            const Poly_Gen_Relation& expected) {
  const Poly_Gen_Relation actual = product.relation_with(generator);
  const Poly_Gen_Relation actual_grid
    = product.domain1().relation_with(generator);
  const Poly_Gen_Relation actual_poly
    = product.domain2().relation_with(generator);
  nout << "generator " << generator << ": grid " << actual_grid
       << ", polyhedron " << actual_poly << ", product " << actual << endl;
  return actual_grid == grid_relation && actual_poly == poly_relation
    && actual == expected && product.OK();
}

/*!
  @verifies PPL-SPEC-001445
*/
bool
check_constraint_certificate(const Product& product,
                             const Constraint& constraint,
                             const Poly_Con_Relation& grid_relation,
                             const Poly_Con_Relation& poly_relation,
                             const Poly_Con_Relation& expected) {
  const Poly_Con_Relation actual = product.relation_with(constraint);
  const Poly_Con_Relation actual_grid
    = product.domain1().relation_with(constraint);
  const Poly_Con_Relation actual_poly
    = product.domain2().relation_with(constraint);
  nout << "constraint " << constraint << ": grid " << actual_grid
       << ", polyhedron " << actual_poly << ", product " << actual << endl;
  return actual_grid == grid_relation && actual_poly == poly_relation
    && actual == expected && product.OK();
}

/*!
  @verifies PPL-SPEC-001445
*/
bool
check_congruence_certificate(const Product& product,
                            const Congruence& congruence,
                            const Poly_Con_Relation& grid_relation,
                            const Poly_Con_Relation& poly_relation,
                            const Poly_Con_Relation& expected) {
  const Poly_Con_Relation actual = product.relation_with(congruence);
  const Poly_Con_Relation actual_grid
    = product.domain1().relation_with(congruence);
  const Poly_Con_Relation actual_poly
    = product.domain2().relation_with(congruence);
  nout << "congruence " << congruence << ": grid " << actual_grid
       << ", polyhedron " << actual_poly << ", product " << actual << endl;
  return actual_grid == grid_relation && actual_poly == poly_relation
    && actual == expected && product.OK();
}

// A = 1/2 + (3/2)Z and B = 2.  The open halfspace excludes the
// lattice point A = -1, while A = 1 is inside the halfspace but off-grid.
/*!
  @verifies PPL-SPEC-001445
*/
bool
lattice_points_and_open_halfspace() {
  Variable A(0);
  Variable B(1);
  Product product(2);
  product.refine_with_congruence((2*A %= 1) / 3);
  product.refine_with_constraint(B == 2);
  product.refine_with_constraint(A > 0);

  const Poly_Gen_Relation yes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation no = Poly_Gen_Relation::nothing();
  bool ok = check_generator_certificate(product, point(A + 4*B, 2),
                                        yes, yes, yes);
  ok &= check_generator_certificate(product, point(-2*A + 4*B, 2),
                                     yes, no, no);
  ok &= check_generator_certificate(product, point(A + 2*B),
                                     no, yes, no);
  return ok;
}

// The grid permits a continuous C direction, but permits only discrete
// steps in A = B.  The polyhedron permits positive C rays, not C lines.
/*!
  @verifies PPL-SPEC-001445
*/
bool
directional_generator_certificates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Product product(3);
  product.refine_with_constraint(A == B);
  product.refine_with_congruence((A %= 0) / 2);
  product.refine_with_constraint(C >= 0);

  const Poly_Gen_Relation yes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation no = Poly_Gen_Relation::nothing();
  bool ok = check_generator_certificate(product, ray(C), yes, yes, yes);
  ok &= check_generator_certificate(product, ray(-C), yes, no, no);
  ok &= check_generator_certificate(product, line(C), yes, no, no);
  ok &= check_generator_certificate(product, ray(A + B), no, yes, no);
  ok &= check_generator_certificate(product, line(A + B), no, yes, no);
  return ok;
}

// At B = 0 the rational lattice point belongs to the closure only.
// A closure point at B = 1 is in the polyhedral closure but off-grid.
/*!
  @verifies PPL-SPEC-001445
*/
bool
rational_closure_point_certificates() {
  Variable A(0);
  Variable B(1);
  Product product(2);
  product.refine_with_constraint(2*A - 2*B == 1);
  product.refine_with_congruence((B %= 0) / 2);
  product.refine_with_constraint(B > 0);

  const Poly_Gen_Relation yes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation no = Poly_Gen_Relation::nothing();
  bool ok = check_generator_certificate(product, closure_point(A, 2),
                                        yes, yes, yes);
  ok &= check_generator_certificate(product, point(A, 2), yes, no, no);
  ok &= check_generator_certificate(product, point(5*A + 4*B, 2),
                                     yes, yes, yes);
  ok &= check_generator_certificate(product, closure_point(3*A + 2*B, 2),
                                     no, yes, no);
  return ok;
}

// The polyhedron certifies the open interval's cutoffs, while the even
// grid certifies exclusion of A = 1.  A = 2 has no component certificate:
// the documented product relation is conservative even though the
// intersection has only that A coordinate.
/*!
  @verifies PPL-SPEC-001445
*/
bool
independent_constraint_certificates() {
  Variable A(0);
  Variable B(1);
  Product product(2);
  product.refine_with_congruence((A %= 0) / 2);
  product.refine_with_constraint(A > 0);
  product.refine_with_constraint(A < 3);
  product.refine_with_constraint(B == 1);

  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation nothing = Poly_Con_Relation::nothing();
  const Poly_Con_Relation saturated
    = included && Poly_Con_Relation::saturates();
  bool ok = check_constraint_certificate(product, A <= 0,
                                         intersects, disjoint, disjoint);
  ok &= check_constraint_certificate(product, A > 0,
                                      intersects, included, included);
  ok &= check_constraint_certificate(product, A >= 3,
                                      intersects, disjoint, disjoint);
  ok &= check_constraint_certificate(product, A == 1,
                                      disjoint, intersects, disjoint);
  ok &= check_constraint_certificate(product, A == 2,
                                      intersects, intersects, nothing);
  ok &= check_constraint_certificate(product, B == 1,
                                      saturated, saturated, saturated);
  return ok;
}

// In 0 < A < 3/4, the lattice A = 1/3 + (2/3)Z has the member 1/3.
// The interval contains no integer, so it rejects the congruences with
// integer hyperplanes even when the grid intersects those congruences.
/*!
  @verifies PPL-SPEC-001445
*/
bool
separated_congruence_levels() {
  Variable A(0);
  Variable B(1);
  Product product(2);
  product.refine_with_congruence((3*A %= 1) / 2);
  product.refine_with_constraint(A > 0);
  product.refine_with_constraint(4*A < 3);
  product.refine_with_constraint(B == 2);

  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  bool ok = check_congruence_certificate(product, (A %= 0) / 1,
                                         intersects, disjoint, disjoint);
  ok &= check_congruence_certificate(product, (A %= 1) / 2,
                                     intersects, disjoint, disjoint);
  ok &= check_congruence_certificate(product, (A %= 0) / 2,
                                     disjoint, disjoint, disjoint);
  ok &= check_congruence_certificate(product, (3*A %= 1) / 2,
                                     included, intersects, included);
  ok &= check_generator_certificate(product, point(A + 6*B, 3),
                                     Poly_Gen_Relation::subsumes(),
                                     Poly_Gen_Relation::subsumes(),
                                     Poly_Gen_Relation::subsumes());
  return ok;
}

// A previously queried product is transformed from A = 1/2 + (3/2)Z
// to A = 3 + 3Z by A := 2*A + B, with B = 2.  The copy retains the old
// model, and a later equality must be shared with both new components.
/*!
  @verifies PPL-SPEC-001445
*/
bool
relation_queries_after_affine_updates() {
  Variable A(0);
  Variable B(1);
  Product product(2);
  product.refine_with_congruence((2*A %= 1) / 3);
  product.refine_with_constraint(A > 0);
  product.refine_with_constraint(B == 2);
  const Poly_Gen_Relation yes = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation no = Poly_Gen_Relation::nothing();
  bool ok = check_generator_certificate(product, point(A + 4*B, 2),
                                        yes, yes, yes);
  const Product original(product);
  product.affine_image(A, 2*A + B);
  ok &= check_generator_certificate(product, point(3*A + 2*B),
                                     yes, yes, yes);
  ok &= check_generator_certificate(product, point(4*A + 2*B),
                                     no, yes, no);
  ok &= check_generator_certificate(original, point(A + 4*B, 2),
                                     yes, yes, yes);

  product.refine_with_constraint(A == 6);
  const Poly_Con_Relation saturated
    = Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  ok &= check_constraint_certificate(product, A == 6,
                                      saturated, saturated, saturated);
  ok &= check_generator_certificate(product, point(6*A + 2*B),
                                     yes, yes, yes);
  ok &= check_generator_certificate(product, point(3*A + 2*B),
                                     no, no, no);
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_product_subsumes_generator);
  DO_TEST(universe_product_constraint_relation_is_conservative);
  DO_TEST(incompatible_component_equalities_constraint_relations);
  DO_TEST(three_dimensional_product_constraint_relations);
  DO_TEST(strict_component_constraint_intersections_remain_conservative);
  DO_TEST(universe_product_congruence_relation_is_conservative);
  DO_TEST(incompatible_component_equalities_congruence_relations);
  DO_TEST(three_dimensional_product_congruence_relations);
  DO_TEST(strict_component_congruence_intersections_remain_conservative);
  DO_TEST(lattice_points_and_open_halfspace);
  DO_TEST(directional_generator_certificates);
  DO_TEST(rational_closure_point_certificates);
  DO_TEST(independent_constraint_certificates);
  DO_TEST(separated_congruence_levels);
  DO_TEST(relation_queries_after_affine_updates);
END_MAIN
