/* Test Polyhedron::bounded_affine_image().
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
 * @verifies PPL-SPEC-001352
 */
bool
bounded_image_matches_independent_bound_intersection() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 4);
  ph.add_constraint(A - B <= 2);
  ph.add_constraint(A - B >= -2);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron kr1 = ph;
  C_Polyhedron kr2 = ph;

  ph.bounded_affine_image(A, 7-B, B+3);

  kr1.generalized_affine_image(A, GREATER_OR_EQUAL, 7-B);
  kr2.generalized_affine_image(A, LESS_OR_EQUAL, B+3);
  kr1.intersection_assign(kr2);

  bool ok = (ph == kr1);

  print_generators(ph,
                   "*** ph.bounded_affine_image(A, 7-B, B+3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
bounded_self_referential_image_matches_intersection() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 4);
  ph.add_constraint(A - B <= 2);
  ph.add_constraint(A - B >= -2);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron kr1 = ph;
  C_Polyhedron kr2 = ph;

  ph.bounded_affine_image(A, 7-3*A+2*B, B+5*A-3);

  kr1.generalized_affine_image(A, GREATER_OR_EQUAL, 7-3*A+2*B);
  kr2.generalized_affine_image(A, LESS_OR_EQUAL, B+5*A-3);
  kr1.intersection_assign(kr2);

  bool ok = (ph == kr1);

  print_generators(ph,
                   "*** ph.bounded_affine_image(A, 7-3*A+2*B, B+5*A-3) ***");
  print_generators(kr1,
                   "*** kr1.bounded_affine_image(A, 7-3*A+2*B, B+5*A-3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
inconsistent_image_interval_is_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.bounded_affine_image(A, A+5, B);

  C_Polyhedron kr1(2, EMPTY);

  bool ok = (ph == kr1);

  print_generators(ph, "*** ph.bounded_affine_image(A, A+5, B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
equal_negative_denominator_bounds_with_negative_slope() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);

  ph.add_constraint(x <= 1);
  ph.add_constraint(x >= 0);
  ph.add_constraint(y <= 2);
  ph.add_constraint(y >= -1);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron kr1(ph);
  C_Polyhedron kr2(ph);

  ph.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1, -1);

  kr1.generalized_affine_image(x, GREATER_OR_EQUAL, -2*x + y + 1, -1);
  kr2.generalized_affine_image(x, LESS_OR_EQUAL, -2*x + y + 1, -1);
  kr1.intersection_assign(kr2);

  bool ok = (kr1 == ph);

  print_constraints(ph,
                    "*** ph.bounded_affine_image("
                    "x, -2*x+y+1, -2*x+y+1, -1) ***");
  print_constraints(kr1,
                    "*** kr1 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
equal_negative_denominator_bounds_with_positive_slope() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);

  ph.add_constraint(x <= 1);
  ph.add_constraint(x >= 0);
  ph.add_constraint(y <= 2);
  ph.add_constraint(y >= -1);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron kr1(ph);
  C_Polyhedron kr2(ph);

  ph.bounded_affine_image(x, 2*x + y + 1, 2*x + y + 1, -1);

  kr1.generalized_affine_image(x, GREATER_OR_EQUAL, 2*x + y + 1, -1);
  kr2.generalized_affine_image(x, LESS_OR_EQUAL, 2*x + y + 1, -1);
  kr1.intersection_assign(kr2);

  bool ok = (kr1 == ph);

  print_constraints(ph,
                    "*** ph.bounded_affine_image("
                    "x, 2*x+y+1, 2*x+y+1, -1) ***");
  print_constraints(kr1,
                    "*** kr1 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
equal_positive_denominator_bounds_with_negative_slope() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);

  ph.add_constraint(x <= 1);
  ph.add_constraint(x >= 0);
  ph.add_constraint(y <= 2);
  ph.add_constraint(y >= -1);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron kr1(ph);
  C_Polyhedron kr2(ph);

  ph.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1);

  kr1.generalized_affine_image(x, GREATER_OR_EQUAL, -2*x + y + 1);
  kr2.generalized_affine_image(x, LESS_OR_EQUAL, -2*x + y + 1);
  kr1.intersection_assign(kr2);

  bool ok = (kr1 == ph);

  print_constraints(ph,
                    "*** ph.bounded_affine_image("
                    "x, -2*x+y+1, -2*x+y+1) ***");
  print_constraints(kr1,
                    "*** kr1 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001352
 */
bool
bounded_image_preserves_empty() {
  Variable A(0);

  C_Polyhedron ph(1);
  ph.add_constraint(A >= 1);
  ph.add_constraint(A <= 0);

  print_constraints(ph, "*** ph ***");

  ph.bounded_affine_image(A, A, 2*A, 3);

  C_Polyhedron kr1(1, EMPTY);

  bool ok = (ph == kr1);

  print_generators(ph, "*** ph.bounded_affine_image(A, A, 2*A, 3) ***");

  return ok;
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001352
*/
template <typename PH>
PH literal_retained_old_value_frame(bool generators) {
  const Variable A(0),B(1),C(2);
  if (generators) {
    Generator_System points;
    points.insert(point(A+C));points.insert(point(3*A+3*C));
    points.insert(point(A+2*B+C));points.insert(point(3*A+2*B+3*C));
    return PH(points);
  }
  PH input(3);
  input.add_constraint(A==C);input.add_constraint(C>=1);
  input.add_constraint(C<=3);input.add_constraint(B>=0);
  input.add_constraint(B<=2);return input;
}
/*!
 * @verifies PPL-SPEC-001352
 */
bool negative_denominator_upper_only_old_value_keeps_the_exact_retained_frame() {
  const Variable A(0),B(1),C(2);
  for (int scale : {1,2,-1,-2}) for (bool generators : {false,true}) {
    C_Polyhedron input=literal_retained_old_value_frame<C_Polyhedron>(generators);
    input.bounded_affine_image(A,scale*(B+2),scale*(A+B),scale);
    C_Polyhedron expected(3);
    expected.add_constraint(C>=2);expected.add_constraint(C<=3);
    expected.add_constraint(B>=0);expected.add_constraint(B<=2);
    expected.add_constraint(A-B>=2);expected.add_constraint(A-B-C<=0);
    if (input!=expected || input.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001352
 */
bool negative_denominator_lower_only_old_value_keeps_the_exact_retained_frame() {
  const Variable A(0),B(1),C(2);
  for (int scale : {1,2,-1,-2}) for (bool generators : {false,true}) {
    C_Polyhedron input=literal_retained_old_value_frame<C_Polyhedron>(generators);
    input.bounded_affine_image(A,scale*(A+B),scale*(B+2),scale);
    C_Polyhedron expected(3);
    expected.add_constraint(C>=1);expected.add_constraint(C<=2);
    expected.add_constraint(B>=0);expected.add_constraint(B<=2);
    expected.add_constraint(A-B-C>=0);expected.add_constraint(A-B<=2);
    if (input!=expected || input.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001352
 */
bool both_old_value_bounds_use_one_common_witness_and_restore_ambient_dimension() {
  const Variable A(0),B(1),C(2);
  for (int scale : {1,2,-1,-2}) for (bool generators : {false,true}) {
    C_Polyhedron input=literal_retained_old_value_frame<C_Polyhedron>(generators);
    input.bounded_affine_image(A,scale*(A+B),scale*(A+B+1),scale);
    C_Polyhedron expected(3);
    expected.add_constraint(C>=1);expected.add_constraint(C<=3);
    expected.add_constraint(B>=0);expected.add_constraint(B<=2);
    expected.add_constraint(A-B-C>=0);expected.add_constraint(A-B-C<=1);
    if (input!=expected || input.space_dimension()!=3 || !input.OK())return false;
  }
  NNC_Polyhedron strict=literal_retained_old_value_frame<NNC_Polyhedron>(false);
  strict.add_constraint(C>1);strict.add_constraint(C<3);
  strict.bounded_affine_image(A,-2*(A+B),-2*(A+B+1),-2);
  NNC_Polyhedron expected(3);
  expected.add_constraint(C>1);expected.add_constraint(C<3);
  expected.add_constraint(B>=0);expected.add_constraint(B<=2);
  expected.add_constraint(A-B-C>=0);expected.add_constraint(A-B-C<=1);
  return strict==expected && strict.space_dimension()==3 && strict.OK();
}
/*!
 * @verifies PPL-SPEC-001352
 */
bool impossible_signed_bound_window_is_empty_with_the_retained_frame() {
  const Variable A(0),B(1),C(2);
  for (int scale : {1,2,-1,-2}) {
    C_Polyhedron input=literal_retained_old_value_frame<C_Polyhedron>(false);
    // Old A=C<=3, but lower B+4 cannot be below upper A+B.
    input.bounded_affine_image(A,scale*(B+4),scale*(A+B),scale);
    if (!input.is_empty() || input.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001352
 */
bool bounded_image_rejections_preserve_literal_inputs_and_allow_identity_followups() {
  const Variable A(0);
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (unsigned request : {0U,1U,2U,3U}) {
      C_Polyhedron input(dim,kind);const C_Polyhedron before(input);
      bool caught=false;
      try {
        if (request==0)input.bounded_affine_image(A,A,A,0);
        else if (request==1)input.bounded_affine_image(Variable(dim),Linear_Expression(0),Linear_Expression(0));
        else if (request==2)input.bounded_affine_image(A,Variable(dim),Linear_Expression(0));
        else input.bounded_affine_image(A,Linear_Expression(0),Variable(dim));
      }
      catch (const std::invalid_argument&) { caught=true; }
      if (!caught || input!=before || !input.OK())return false;
      if (dim!=0)input.bounded_affine_image(A,A,A);
      if (input!=before)return false;
    }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(bounded_image_matches_independent_bound_intersection);
  DO_TEST_F8A(bounded_self_referential_image_matches_intersection);
  DO_TEST(inconsistent_image_interval_is_empty);
  DO_TEST(equal_negative_denominator_bounds_with_negative_slope);
  DO_TEST(equal_negative_denominator_bounds_with_positive_slope);
  DO_TEST(equal_positive_denominator_bounds_with_negative_slope);
  DO_TEST(bounded_image_preserves_empty);
  DO_TEST(negative_denominator_upper_only_old_value_keeps_the_exact_retained_frame);
  DO_TEST(negative_denominator_lower_only_old_value_keeps_the_exact_retained_frame);
  DO_TEST(both_old_value_bounds_use_one_common_witness_and_restore_ambient_dimension);
  DO_TEST(impossible_signed_bound_window_is_empty_with_the_retained_frame);
  DO_TEST(bounded_image_rejections_preserve_literal_inputs_and_allow_identity_followups);
END_MAIN
