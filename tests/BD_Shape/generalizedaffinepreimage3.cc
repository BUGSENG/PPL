/* Test BD_Shape::generalized_affine_preimage().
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

namespace {

/*! @verifies PPL-SPEC-001116 */
bool
multivariate_equality_preimage_preserves_only_untouched_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  // A binary pivot keeps the native floating tableau's exported rows in
  // range; wider profiles retain the original ternary pivot.
  const int pivot = 2;
#else
  const int pivot = 3;
#endif
  Linear_Expression e1(pivot*B + C);
  Linear_Expression e2(2*A);

  TBD_Shape bds(4);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C <= 1);
  bds.add_constraint(D <= 2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(C >= 0);
  bds.add_constraint(D >= 0);

  print_constraints(bds, "*** bds ***");

  // Every A in [0, 1] admits post-state B = 2*A/pivot and C = 0.
  bds.generalized_affine_preimage(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(D <= 2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(D >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(3*B + C, "
                    "EQUAL, 2*A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001116 */
bool
reject_expression_preimage_rhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a variable in the `rhs' expression that
    // does not appear in the BDS.

    bds.generalized_affine_preimage(A + B, GREATER_OR_EQUAL, B + C);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001116 */
bool
reject_expression_preimage_lhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a variable in the `lhs' expression that
    // does not appear in the BDS.
    bds.generalized_affine_preimage(B + C, LESS_OR_EQUAL, A + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001116 */
bool
reject_expression_preimage_strict_greater_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 0);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a strict relation symbol.
    bds.generalized_affine_preimage(A + B, GREATER_THAN, B + C);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001116 */
bool
reject_expression_preimage_strict_less_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a strict relation symbol.
    bds.generalized_affine_preimage(B + C, LESS_THAN, A + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001116 Checks inconsistent finite post-state
    guards before forgetting the overwritten coordinates. */
bool
infeasible_multivariate_equality_preimage_is_empty() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape bds(4);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B >= 9);
  bds.add_constraint(B <= 13);
  bds.add_constraint(C >= 3);
  bds.add_constraint(C <= 5);
  bds.add_constraint(D >= 0);
  bds.add_constraint(D <= 2);
  // The post-state requires 3*B+C >= 30, but untouched 2*A <= 2.
  bds.generalized_affine_preimage(3*B + C, EQUAL, 2*A);
  return bds.is_empty() && bds.space_dimension() == 4 && bds.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(multivariate_equality_preimage_preserves_only_untouched_axes);
  DO_TEST(infeasible_multivariate_equality_preimage_is_empty);
  DO_TEST(reject_expression_preimage_rhs_outside_space);
  DO_TEST(reject_expression_preimage_lhs_outside_space);
  DO_TEST(reject_expression_preimage_strict_greater_relation);
  DO_TEST(reject_expression_preimage_strict_less_relation);
END_MAIN

