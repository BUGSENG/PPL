/* Test Polyhedron::affine_form_image on interval linear forms.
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

// The binary roundings of one third require denominators beyond the native
// narrow coefficient types. Use an exact dyadic fraction in those profiles.
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
constexpr int fixture_divisor = 4;
#else
constexpr int fixture_divisor = 3;
#endif

// Tests ph.affine_form_image(B, 3).
/*!
  \brief Check polyhedral assign constant linear form.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_assign_constant_linear_form() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  FP_Interval_Abstract_Store store(3);
  FP_Interval tmp(0);
  store.set_interval(B, tmp);
  tmp.lower() = -2;
  tmp.upper() = 2;
  store.set_interval(A, tmp);
  tmp.lower() = -1;
  tmp.upper() = 1;
  store.set_interval(C, tmp);
  C_Polyhedron ph(3);
  ph.add_constraint(C == 0);
  ph.add_constraint(A == -2);
  tmp = 3;
  FP_Linear_Form l(tmp);

  ph.affine_form_image(B, l);
  print_constraints(ph, "*** ph.affine_form_image(B, 3) ***");

  C_Polyhedron known_result(3, EMPTY);
  known_result.add_generator(point(-2 * A + 3 * B));
  print_constraints(known_result, "*** know_result ***");

  bool ok = (ph == known_result);
  return ok;
}

// Tests ph.affine_form_image(A, A + B + 1).
/*!
  \brief Check polyhedral affine form shear preserves triangle.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_affine_form_shear_preserves_triangle() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(1);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  C_Polyhedron ph(2);
  ph.add_constraint(A >= B);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A <= 3);
  FP_Linear_Form l(A);
  l += B;
  l += tmp;
  ph.affine_form_image(A, l);
  print_constraints(ph, "*** ph.affine_form_image(A, A + B + 1) ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - 2*B - 1 >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B <= 4);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (ph == known_result);

  return ok;
}

// Tests ph.affine_form_image(A, (A + 1) / 2).
/*!
  \brief Check polyhedral affine form half scale translated quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_affine_form_half_scale_translated_quadrant() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(FP_Interval::boundary_type(1 / 2.0));
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  gs.insert(ray(B));
  C_Polyhedron ph(gs);
  FP_Linear_Form l(A);
  l *= tmp;
  l += tmp;
  ph.affine_form_image(A, l);
  print_constraints(ph, "*** ph.affine_form_image(A, (A + 1) / 2) ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(2*A >= 1);
  known_result.add_constraint(B >= 0);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (ph == known_result);

  return ok;
}

// Tests the image of A under a negative multiple of B + 2.
/*!
  \brief Check polyhedral negative divisor image contains exact singleton.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_negative_divisor_image_contains_exact_singleton() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(-1);
  tmp /= FP_Interval(fixture_divisor);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A));
  FP_Linear_Form l(B);
  l *= tmp;
  tmp += tmp;
  l += tmp;
  ph.affine_form_image(A, l);
  print_constraints(ph, "*** ph after the negative-divisor image of A ***");

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(-2*A, fixture_divisor));
  print_constraints(known_result, "*** known_result ***");

  bool ok = (ph.contains(known_result));

  return ok;
}

// Tests the image of B under a negative multiple of A - B + 2.
/*!
  \brief Check polyhedral negative divisor self image contains exact polygon.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_negative_divisor_self_image_contains_exact_polygon() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(2);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  C_Polyhedron ph(2);
  ph.add_constraint(A >= 2);
  ph.add_constraint(A <= 3);
  ph.add_constraint(B >= 1);
  ph.add_constraint(2*A >= B);
  FP_Linear_Form l(A);
  l += tmp;
  l -= B;
  l /= FP_Interval(-fixture_divisor);

  ph.affine_form_image(B, l);
  print_constraints(ph,
    "*** ph after the negative-divisor image of B ***");

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(2*A));
  known_result.add_generator(
    point(2*fixture_divisor*A - 3*B, fixture_divisor));
  known_result.add_generator(point(3*fixture_divisor*A + B, fixture_divisor));
  known_result.add_generator(
    point(3*fixture_divisor*A - 4*B, fixture_divisor));
  print_constraints(known_result, "*** known_result ***");

  bool ok = (ph.contains(known_result));

  return ok;
}

// Tests ph.affine_form_image(A, (-A - 1) / (-1)).
/*!
  \brief Check polyhedral double negation linear form translates square.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_double_negation_linear_form_translates_square() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(-1);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  FP_Linear_Form l(-A);
  l += tmp;
  l /= tmp;
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(A));
  gs.insert(point(B));
  gs.insert(point(A + B));
  C_Polyhedron ph(gs);
  ph.affine_form_image(A, l);
  print_constraints(ph,
    "*** ph.affine_form_image(A, (-A - 1) / (-1)) ***");

  Generator_System known_gs;
  known_gs.insert(point(A));
  known_gs.insert(point(2*A));
  known_gs.insert(point(A + B));
  known_gs.insert(point(2*A + B));
  C_Polyhedron known_result(known_gs);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** known_result ***");

  return ok;
}

// Tests affine_form_image on NNC_Polyhedron.
/*!
  \brief Check nnc affine form images preserve strict halfline boundaries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
nnc_affine_form_images_preserve_strict_halfline_boundaries() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(2);
  store.set_interval(A, tmp);
  store.set_interval(B, tmp);
  FP_Linear_Form l(A);

  NNC_Polyhedron p1(2);
  p1.add_constraint(B == 0);
  p1.add_constraint(-A > 0);

  NNC_Polyhedron p2(2);
  p2.add_constraint(B == 0);
  p2.add_constraint(A >= 0);

  p1.affine_form_image(B, l);
  print_constraints(p1, "*** p1.affine_form_image(B, A) ***");
  NNC_Polyhedron known_result1(2);
  known_result1.add_constraint(A - B == 0);
  known_result1.add_constraint(A < 0);
  print_constraints(p1, "*** known_result1 ***");
  bool ok1 = (p1 == known_result1);

  l += tmp;
  p2.affine_form_image(B, l);
  print_constraints(p2, "*** p2.affine_form_image(B, A + 2) ***");
  NNC_Polyhedron known_result2(2);
  known_result2.add_constraint(A - B == -2);
  known_result2.add_constraint(A >= 0);
  print_constraints(p2, "*** known_result2 ***");
  bool ok2 = (p2 == known_result2);

  return ok1 && ok2;
}

} // namespace

BEGIN_MAIN
  DO_TEST(polyhedral_assign_constant_linear_form);
  DO_TEST(polyhedral_affine_form_shear_preserves_triangle);
  DO_TEST(polyhedral_affine_form_half_scale_translated_quadrant);
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
  DO_TEST(polyhedral_negative_divisor_image_contains_exact_singleton);
  DO_TEST(polyhedral_negative_divisor_self_image_contains_exact_polygon);
#else
  if (sizeof(ANALYZER_FP_FORMAT) == 4) {
    DO_TEST_F32A(polyhedral_negative_divisor_image_contains_exact_singleton);
#if defined(PPL_NATIVE_INTEGERS) && PPL_COEFFICIENT_BITS == 32 && defined(NDEBUG)
    DO_TEST(polyhedral_negative_divisor_self_image_contains_exact_polygon);
#else
    DO_TEST_F64A(polyhedral_negative_divisor_self_image_contains_exact_polygon);
#endif
  }
  else if (sizeof(ANALYZER_FP_FORMAT) == 8) {
    DO_TEST_F64A(polyhedral_negative_divisor_image_contains_exact_singleton);
    DO_TEST_F64(polyhedral_negative_divisor_self_image_contains_exact_polygon);
  }
  else {
    DO_TEST_F64(polyhedral_negative_divisor_image_contains_exact_singleton);
    DO_TEST_F64(polyhedral_negative_divisor_self_image_contains_exact_polygon);
  }
#endif
  DO_TEST(polyhedral_double_negation_linear_form_translates_square);
  DO_TEST(nnc_affine_form_images_preserve_strict_halfline_boundaries);
END_MAIN
