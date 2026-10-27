/* Test Polyhedron::add_congruence().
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

/*!
 * @verifies PPL-SPEC-001339
 */
bool
add_tautology_then_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_congruence(Linear_Expression(0) %= 0);
  ph.add_congruence((B == 5) / 0);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B == 5);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
add_zero_modulus_equality_after_scaled_tautology() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);

  ph.add_congruence((0*(A + B) %= 0) / 4);
  ph.add_congruence((A == -1) / 0);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A == -1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
congruences_preserve_empty_polyhedron() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.add_congruence((A - B == 0) / 0);
  ph.add_congruence((Linear_Expression(0) %= 1) / 2);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph after adding congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
zero_dimensional_tautology_preserves_universe() {
  C_Polyhedron ph(0);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(0);

  ph.add_congruence((Linear_Expression::zero() %= 0) / 2);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph after adding congruence ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
zero_dimensional_inconsistent_equality_is_empty() {
  C_Polyhedron ph(0);

  print_constraints(ph, "*** ph ***");

  ph.add_congruence((Linear_Expression::zero() %= 1) / 0);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph after adding congruence ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
tautology_then_equality_remains_nonempty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_congruence(0*A %= 0);
  ph.add_congruence((B == 5) / 0);
  bool b = !ph.is_empty();

  C_Polyhedron known_result(2);
  known_result.add_constraint(B == 5);

  bool ok = b && (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
divisible_constant_then_equality_remains_nonempty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);

  ph.add_congruence((Linear_Expression(0) %= 8) / 4);
  ph.add_congruence((A == -1) / 0);
  bool b = !ph.is_empty();

  C_Polyhedron known_result(2);
  known_result.add_constraint(A == -1);

  bool ok = b && (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
inconsistent_congruences_leave_empty_nonempty_flag_false() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.add_congruence((A - B == 0) / 0);
  ph.add_congruence((Linear_Expression(0) %= 1) / 2);
  bool b = !ph.is_empty();

  bool ok = !b && (ph == known_result);

  print_constraints(ph, "*** ph after adding congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
zero_dimensional_tautology_remains_nonempty() {
  C_Polyhedron ph(0);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(0);

  ph.add_congruence((Linear_Expression::zero() %= 0) / 2);
  bool b = !ph.is_empty();

  bool ok = b && (ph == known_result);

  print_constraints(ph, "*** ph after adding congruence ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
zero_dimensional_contradiction_clears_nonempty_flag() {
  C_Polyhedron ph(0);

  print_constraints(ph, "*** ph ***");

  ph.add_congruence((Linear_Expression::zero() %= 1) / 0);
  bool b = !ph.is_empty();

  C_Polyhedron known_result(0, EMPTY);

  bool ok = !b && (ph == known_result);

  print_constraints(ph, "*** ph after adding congruence ***");

  return ok;
}

} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001339
 */
bool single_congruence_dimension_rejection_preserves_both_inputs_and_literal_followups() {
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    C_Polyhedron actual(dim,kind);const C_Polyhedron before(actual);
    const Congruence wrong=(Variable(dim)==0)/0,saved_wrong(wrong);
    bool caught=false;try { actual.add_congruence(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || actual!=before || wrong!=saved_wrong)return false;
    C_Polyhedron expected(dim,kind);
    if (dim>0) {
      const Variable last(dim-1);actual.add_congruence((2*last==3)/0);
      expected.add_constraint(2*last==3);
    }
    else actual.add_congruence((Linear_Expression(0)==0)/0);
    if (actual!=expected || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001339
 */
bool nontrivial_proper_congruence_rejection_is_independent_of_cached_emptiness() {
  const Variable A(0);
  for (dimension_type dim : {1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    C_Polyhedron actual(dim,kind);const C_Polyhedron before(actual);
    const Congruence unsupported=(A%=1)/3,saved(unsupported);
    bool caught=false;try { actual.add_congruence(unsupported); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || actual!=before || unsupported!=saved)return false;
    actual.add_congruence((A==2)/0);C_Polyhedron expected(dim,kind);expected.add_constraint(A==2);
    if (actual!=expected || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001339
 */
bool signed_equality_congruences_retain_the_exact_affine_rational_frame() {
  const Variable A(0),B(1);
  for (int sign : {-1,1}) {
    C_Polyhedron actual(3);actual.add_congruence((2*B==1)/0);
    actual.add_congruence((sign*(2*A-4*B)==sign*6)/0);
    C_Polyhedron expected(3);expected.add_constraint(A==4);expected.add_constraint(2*B==1);
    if (actual!=expected || !actual.OK())return false;
    actual.add_congruence((A==5)/0);
    if (actual!=C_Polyhedron(3,EMPTY) || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001339
 */
bool constant_proper_residues_have_literal_boolean_effects_and_point_recovery() {
  for (dimension_type dim : {0U,1U,3U}) for (int sign : {-1,1}) {
    C_Polyhedron actual(dim);
    actual.add_congruence((Linear_Expression(sign*6)%=sign*2)/4);
    if (actual!=C_Polyhedron(dim))return false;
    actual.add_congruence((Linear_Expression(sign*7)%=sign*2)/4);
    if (actual!=C_Polyhedron(dim,EMPTY))return false;
    actual.add_congruence((Linear_Expression(sign*6)%=sign*2)/4);
    if (!actual.is_empty())return false;
    actual.add_generator(point());C_Polyhedron origin(dim);
    for (dimension_type i=0;i<dim;++i)origin.add_constraint(Variable(i)==0);
    if (actual!=origin || !actual.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(add_tautology_then_fixed_coordinate);
  DO_TEST(add_zero_modulus_equality_after_scaled_tautology);
  DO_TEST(congruences_preserve_empty_polyhedron);
  DO_TEST(zero_dimensional_tautology_preserves_universe);
  DO_TEST(zero_dimensional_inconsistent_equality_is_empty);
  DO_TEST(tautology_then_equality_remains_nonempty);
  DO_TEST(divisible_constant_then_equality_remains_nonempty);
  DO_TEST(inconsistent_congruences_leave_empty_nonempty_flag_false);
  DO_TEST(zero_dimensional_tautology_remains_nonempty);
  DO_TEST(zero_dimensional_contradiction_clears_nonempty_flag);
  DO_TEST(single_congruence_dimension_rejection_preserves_both_inputs_and_literal_followups);
  DO_TEST(nontrivial_proper_congruence_rejection_is_independent_of_cached_emptiness);
  DO_TEST(signed_equality_congruences_retain_the_exact_affine_rational_frame);
  DO_TEST(constant_proper_residues_have_literal_boolean_effects_and_point_recovery);
END_MAIN
