/* Test Octagonal_Shape::affine_preimage().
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

namespace {

/*!
  @verifies PPL-SPEC-001207
*/
bool
copy_preimage_projects_old_target() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x <= 2);
  oc1.add_constraint(x - y <= 3);
  oc1.add_constraint(y <= 2);

  print_constraints(oc1, "*** oc1 ***");

  oc1.affine_preimage(x, y);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.affine_preimage(x, y) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
offset_copy_preimage_preserves_source_halfspace() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A - B - 3 >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, B - 1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, B-1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
self_translation_preimage_shifts_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + B >= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, 2*A + 2, 2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, 2*A + 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
constant_preimage_forgets_valid_target_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, Linear_Expression(3));

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_translation_preimage_raises_lower_endpoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, B - 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(B >= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
reject_affine_preimage_zero_denominator() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x + y >= 0);
  oct.add_constraint(x >= 0);
  oct.add_constraint(z <= 2);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::affine_preimage(v, e, d): it is illegal to apply
    // the method to a linear expression with the denominator equal to
    // zero.
    Coefficient d = 0;
    oct.affine_preimage(y, y + 1, d);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
reject_copy_preimage_rhs_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x - y >= 2);
  oct.add_constraint(y <= 7);

  try {
    // This is an invalid use of method
    // Octagonal_Shape::affine_preimage(v, expr, d): it is illegal to
    // apply this method to a variable that is not in the space of
    // the polyhedron.
    oct.affine_preimage(x, z - 2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
reject_affine_preimage_target_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x - y >= 2);
  oct.add_constraint(y <= 7);

  try {
    // This is an invalid use of method
    // Octagonal_Shape::affine_preimage(v, expr, d): it is illegal to
    // apply this method to a variable that is not in the space of
    // the polyhedron.
    oct.affine_preimage(z, x - 2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
affine_preimage_preserves_hidden_empty_poststate() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B <= -2);
  oc.add_constraint(B - A >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, A + 3);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, A + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
fractional_self_preimage_derives_negative_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, 3*A, 2);

  Octagonal_Shape<mpq_class> mpq_known_result(3);
  mpq_known_result.add_constraint(3*A <= -2);

  bool ok = check_result(oc, mpq_known_result,
                         "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(oc, "*** oc.affine_preimage(A, 3*A, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
check_cross_variable_unit_preimage(bool reflected) {
  const Variable C(2);
  const int sign = reflected ? -1 : 1;
  const int offset = reflected ? 3 : 1;

  for (const dimension_type target_id : {dimension_type(0), dimension_type(1)}) {
    const Variable target(target_id), source(1 - target_id);
    C_Polyhedron expected(3);
    expected.add_constraint(source >= 0);
    expected.add_constraint(source <= 2);
    expected.add_constraint(C == 4);
    for (const int denominator : {2, -2}) {
      TOctagonal_Shape input(3);
      input.add_constraint(source >= 0);
      input.add_constraint(source <= 2);
      input.add_constraint(target - sign*source == offset);
      input.add_constraint(C == 4);
      C_Polyhedron reference(input.constraints());
      const Linear_Expression expr = denominator*(sign*source + offset);
      reference.affine_preimage(target, expr, denominator);
      TOctagonal_Shape result(input);
      result.affine_preimage(target, expr, denominator);
      const C_Polyhedron after(result.constraints());
      print_constraints(result, "*** cross-variable unit preimage ***");
      // The post-state equality becomes a tautology.  The old target
      // is free, the source stays in [0,2], and C remains equal to 4.
      if (!input.OK() || !result.OK() || !reference.OK() || !after.OK()
          || !expected.OK() || reference != expected || after != expected
          || !after.relation_with(point(-7*target + 4*C))
               .implies(Poly_Gen_Relation::subsumes())
          || !after.relation_with(point(7*target + 2*source + 4*C))
               .implies(Poly_Gen_Relation::subsumes())) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
test_cross_variable_positive_unit_preimage() {
  return check_cross_variable_unit_preimage(false);
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
test_cross_variable_negative_unit_preimage() {
  return check_cross_variable_unit_preimage(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_preimage_projects_old_target);
  DO_TEST(offset_copy_preimage_preserves_source_halfspace);
  DO_TEST(self_translation_preimage_shifts_lower_bound);
  DO_TEST(constant_preimage_forgets_valid_target_bound);
  DO_TEST(negative_translation_preimage_raises_lower_endpoint);
  DO_TEST(reject_affine_preimage_zero_denominator);
  DO_TEST(reject_copy_preimage_rhs_outside_space);
  DO_TEST(reject_affine_preimage_target_outside_space);
  DO_TEST(affine_preimage_preserves_hidden_empty_poststate);
  DO_TEST(fractional_self_preimage_derives_negative_upper_bound);
  DO_TEST(test_cross_variable_positive_unit_preimage);
  DO_TEST(test_cross_variable_negative_unit_preimage);
END_MAIN
