/* Test Partially_Reduced_Product<>::Constraints_Product.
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

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron Poly;

#ifdef REVERSED_TESTS
/*!
  @verifies PPL-SPEC-001436
  @verifies PPL-SPEC-001439
*/
typedef Domain_Product<Grid, Poly>::Constraints_Product PolyGrid;
/*!
  @verifies PPL-SPEC-001439
*/
typedef Domain_Product<TBox, Poly>::Constraints_Product PolyBox;
/* @verifies PPL-SPEC-001433 */
typedef Domain_Product<TBox, Grid>::Constraints_Product GridBox;
#else
/*!
  @verifies PPL-SPEC-001436
  @verifies PPL-SPEC-001439
*/
typedef Domain_Product<Poly, Grid>::Constraints_Product PolyGrid;
/*!
  @verifies PPL-SPEC-001439
*/
typedef Domain_Product<Poly, TBox>::Constraints_Product PolyBox;
/* @verifies PPL-SPEC-001433 */
typedef Domain_Product<Grid, TBox>::Constraints_Product GridBox;
#endif

namespace {

// Constraints_Reduction with non-strict constraints and
// equality found. Positive coefficients.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_shares_positive_rational_equality() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(3*A >= 7);
  cs.insert(3*A <= 7);
  cp.refine_with_constraints(cs);

  PolyGrid known_cp(2);

  known_cp.refine_with_constraint(3*A == 7);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = ok && cp == known_cp;
    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction with non-strict constraints and
// equality found. Negative coefficients.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_shares_negative_rational_equality() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(2*A >= -9);
  cs.insert(2*A <= -9);
  cp.refine_with_constraints(cs);

  PolyGrid known_cp(2);

  known_cp.refine_with_constraint(2*A == -9);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = ok && cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction with strict lower bound and an equality
// is found.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_detects_inconsistent_strict_lower_bound() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(A > 0);
  cs.insert(A <= 0);
  cp.refine_with_constraints(cs);

  PolyGrid known_cp(2, EMPTY);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = ok && cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction with strict upper bound and an equality
// is found.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_with_strict_upper_bound() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A < 3);
  cp.refine_with_constraints(cs);
  cp.refine_with_congruence((A %= 1)/ 0);

  PolyGrid known_cp(2);

  known_cp.refine_with_constraint(A == 1);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = ok && cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction where emptiness is found.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_detects_interval_grid_incompatibility() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 2);
  cp.refine_with_constraints(cs);
  cp.refine_with_congruence((A %= 0)/ 0);

  PolyGrid known_cp(2, EMPTY);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction where emptiness is found.
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_detects_fixed_coordinate_grid_incompatibility() {
  Variable A(0);
  Variable B(1);

  PolyGrid cp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 1);
  cp.refine_with_constraints(cs);
  cp.refine_with_congruence((A %= 0)/ 2);

  PolyGrid known_cp(2, EMPTY);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// Constraints_Reduction that calls constraints()
// and hence reduce().
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_query_triggers_constraints_product_reduction() {
  Variable A(0);

  PolyGrid cp(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 2);
  cp.refine_with_constraints(cs);
  cp.refine_with_congruence((A %= 0)/ 2);

  bool ok = cp.OK();

  Constraint_System cs1 = cp.constraints();

  PolyGrid known_cp(1);
  known_cp.refine_with_constraints(cs1);
  known_cp.refine_with_congruence((A %= 0)/ 2);

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = (cp == known_cp);
    print_constraints(cp,
                      "*** after known_cp check: cp constraints ***");
    print_congruences(cp,
                      "*** after known_cp check: cp congruences ***");
    if (!ok) {
      print_constraints(known_cp,
                        "*** known_cp constraints ***");
      print_congruences(known_cp,
                        "*** known_cp congruences ***");
    }
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001439
*/
bool
relational_constraints_reduce_coupled_product_components() {
  Variable A(0);
  Variable B(1);

  PolyBox cp(2);

  Constraint_System cs;
  cs.insert(A + B >= 0);
  cs.insert(A + B <= 1);
  cs.insert(A - 2*B <= 10);
  cs.insert(A - 2*B >= 0);
  cp.refine_with_constraints(cs);
  cp.refine_with_constraint(A >= 4);

  PolyBox known_cp(2);
  known_cp.refine_with_constraint(A == 4);
  known_cp.refine_with_constraint(B == -3);

  bool ok = cp.OK();

  print_congruences(cp, "*** after ok check: cp congruences ***");
  print_constraints(cp, "*** after ok check: cp constraints ***");

  if (ok) {
    ok = ok && cp == known_cp;

    print_congruences(cp, "*** after known_cp check: cp congruences ***");
    print_constraints(cp, "*** after known_cp check: cp constraints ***");
  }

  return ok;
}

// space_dimension()
/*!
  @verifies PPL-SPEC-001439
*/
bool
constraint_reduction_preserves_ambient_dimension() {
  Variable A(0);
  Variable E(4);

  Constraint_System cs;
  cs.insert(A + E <= 9);
  cs.insert(A + E >= 9);

  PolyGrid cp(5);
  cp.refine_with_constraints(cs);

  bool cons_ok = (cp.space_dimension() == 5);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return cons_ok;
}

/*! Copies and assignments preserve a pending equality-sharing reduction.
 * @verifies PPL-SPEC-001435
 * @verifies PPL-SPEC-001439
 */
bool
copies_preserve_pending_constraint_reduction() {
  const Variable A(0), B(1);
  Constraint_System cs(A + B <= 9);
  PolyGrid source(2);
  source.refine_with_constraints(cs);
  source.refine_with_constraint(A >= 9);
  source.refine_with_constraint(A <= 9);

  const PolyGrid copied(source);
  PolyGrid assigned(2, EMPTY);
  assigned = source;
  source.refine_with_constraint(B <= -1);

  NNC_Polyhedron expected_poly(2);
  expected_poly.add_constraint(A == 9);
  expected_poly.add_constraint(B <= 0);
  const PolyGrid expected(expected_poly);
  return copied == expected && assigned == expected && source != expected
    && copied.OK() && assigned.OK() && source.OK();
}

/*! Both congruence accessors share equalities implied by opposing bounds.
 * @verifies PPL-SPEC-001434
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001443
 */
bool
congruence_queries_share_implied_affine_equalities() {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System generators;
  generators.insert(grid_point(9*A + 2*B));
  generators.insert(grid_line(A + C));
  const Grid expected(generators);

  for (unsigned minimized = 0; minimized != 2; ++minimized) {
    PolyGrid product(3);
    product.refine_with_constraint(A - C <= 9);
    product.refine_with_constraint(A - C >= 9);
    product.refine_with_constraint(B == 2);
    const Congruence_System cgs = minimized
      ? product.minimized_congruences() : product.congruences();
    if (Grid(cgs) != expected || product.affine_dimension() != 1
        || product.domain1().affine_dimension() != 1
        || product.domain2().affine_dimension() != 1 || !product.OK())
      return false;
  }
  return true;
}

/*! Constraint accessors propagate a fixed coordinate through a shared equality.
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001443
 */
bool
constraint_queries_propagate_coupled_fixed_coordinates() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron expected(3);
  expected.add_constraint(A > 9);
  expected.add_constraint(B == 11);
  expected.add_constraint(C == -8);

  for (unsigned minimized = 0; minimized != 2; ++minimized) {
    PolyGrid product(3);
    product.refine_with_congruence((B + C %= 3) / 0);
    product.refine_with_constraint(A > 9);
    product.refine_with_constraint(B <= 11);
    product.refine_with_constraint(B >= 11);
    const Constraint_System cs = minimized
      ? product.minimized_constraints() : product.constraints();
    if (NNC_Polyhedron(cs) != expected || !product.OK())
      return false;
  }
  return true;
}

/*! Reduction exposes incompatible fixed values through either descriptor view.
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001443
 * @verifies PPL-SPEC-001444
 */
bool
constraint_queries_propagate_incompatible_fixed_values() {
  const Variable A(0);
  PolyGrid product(2);
  product.refine_with_constraint(A >= 1);
  product.refine_with_constraint(A <= 1);
  product.refine_with_congruence((A %= 3) / 0);
  if (!product.OK())
    return false;

  const Constraint_System cs = product.constraints();
  return NNC_Polyhedron(cs).is_empty() && Grid(cs).is_empty()
    && Grid(product.congruences()).is_empty() && product.is_empty()
    && product.is_bounded() && product.domain1().is_empty()
    && product.domain2().is_empty() && product.OK();
}

/*! Opposing bounds and a grid equality determine a bounded singleton.
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001443
 * @verifies PPL-SPEC-001444
 */
bool
constraint_queries_preserve_a_bounded_singleton() {
  const Variable A(0), B(1);
  PolyGrid product(2);
  product.refine_with_constraint(A >= 1);
  product.refine_with_constraint(A <= 1);
  product.refine_with_congruence((A %= 1) / 3);
  product.refine_with_congruence((B %= 1) / 0);
  if (!product.OK())
    return false;

  Grid_Generator_System generators;
  generators.insert(grid_point(A + B));
  const Grid expected(generators);
  const Constraint_System cs = product.constraints();
  return Grid(cs) == expected && !product.is_empty() && product.is_bounded()
    && product.affine_dimension() == 0 && product.OK();
}

/*! A fixed slice closes an otherwise open polyhedral component.
 * @verifies PPL-SPEC-001439
 * @verifies PPL-SPEC-001444
 */
bool
constraint_reduction_closes_a_fixed_slice() {
  const Variable A(0);
  PolyGrid product(3);
  product.refine_with_constraint(A < 3);
  if (product.is_topologically_closed())
    return false;
  product.refine_with_congruence((A %= 2) / 0);
  return product.is_topologically_closed() && !product.is_empty()
    && product.affine_dimension() == 2 && product.OK();
}

/*! Congruence-system construction preserves an affine line and fixed values.
 * @verifies PPL-SPEC-001436
 */
bool
construct_constraint_product_from_affine_line_congruences() {
  const Variable A(0), B(1), C(2);
  Congruence_System cgs;
  cgs.insert(A - C == 9);
  cgs.insert(B == 21);
  const PolyGrid product(cgs);

  Grid_Generator_System generators;
  generators.insert(grid_point(9*A + 21*B));
  generators.insert(grid_line(A + C));
  const PolyGrid expected{Grid(generators)};
  return product == expected && product.affine_dimension() == 1 && product.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(constraint_reduction_shares_positive_rational_equality);
  DO_TEST(constraint_reduction_shares_negative_rational_equality);
  DO_TEST(constraint_reduction_detects_inconsistent_strict_lower_bound);
  DO_TEST(constraint_reduction_with_strict_upper_bound);
  DO_TEST(constraint_reduction_detects_interval_grid_incompatibility);
  DO_TEST(constraint_reduction_detects_fixed_coordinate_grid_incompatibility);
  DO_TEST(constraint_query_triggers_constraints_product_reduction);
  DO_TEST(relational_constraints_reduce_coupled_product_components);
  DO_TEST(constraint_reduction_preserves_ambient_dimension);
  DO_TEST(copies_preserve_pending_constraint_reduction);
  DO_TEST(congruence_queries_share_implied_affine_equalities);
  DO_TEST(constraint_queries_propagate_coupled_fixed_coordinates);
  DO_TEST(constraint_queries_propagate_incompatible_fixed_values);
  DO_TEST(constraint_queries_preserve_a_bounded_singleton);
  DO_TEST(constraint_reduction_closes_a_fixed_slice);
  DO_TEST(construct_constraint_product_from_affine_line_congruences);
END_MAIN
