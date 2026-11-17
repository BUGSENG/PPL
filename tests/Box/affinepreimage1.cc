/* Test Box::affine_preimage().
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
  @verifies PPL-SPEC-001022
*/
bool
copy_preimage_projects_old_target_axis() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.affine_preimage(x, y);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_preimage(x, y) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001022
*/
bool
offset_copy_preimage_preserves_source_halfspace() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.affine_preimage(A, B-1);

  Rational_Box known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_preimage(A, B-1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001022
*/
bool
self_translation_preimage_shifts_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 2);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.affine_preimage(A, 2*A + 2, 2);

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_preimage(A, 2*A + 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001022
*/
bool
constant_preimage_forgets_valid_target_bound() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 2);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.affine_preimage(B, Linear_Expression(3));

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_preimage(B, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001022
*/
bool
reject_preimage_with_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBox box(2);

  try {
    // This is an incorrect use of the method
    // Box::affine_preimage(v, expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    box.affine_preimage(x, x + 1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001022
*/
bool
reject_preimage_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  try {
    // This is an incorrect use of the method
    // Box::affine_preimage(v, expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the box.
    box.affine_preimage(y, z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001022
*/
TBox literal_box_preimage_frame(int lower,int upper,bool open_lower=false,bool open_upper=false) {
  const Variable A(0),B(1);
  TBox result(3);
  result.add_constraint(open_lower ? A>lower : A>=lower);
  result.add_constraint(open_upper ? A<upper : A<=upper);
  result.add_constraint(B==3);return result;
}
/*!
  @verifies PPL-SPEC-001022
*/
bool noninvertible_scaled_assignments_release_the_old_axis_and_keep_other_axes() {
  const Variable A(0),B(1);
  for (int scale : {2,3,-2,-3}) {
    TBox input=literal_box_preimage_frame(1,2);
    input.affine_preimage(A,scale*(B-1),scale);
    TBox expected(3);expected.add_constraint(B==3);
    if (input!=expected || input.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*!
  @verifies PPL-SPEC-001022
*/
bool constant_assignment_preimages_respect_each_open_endpoint() {
  const Variable A(0),B(1);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true})
    for (int value : {1,2}) for (int scale : {2,-2}) {
      TBox input=literal_box_preimage_frame(1,2,open_lower,open_upper);
      input.affine_preimage(A,scale*(B+value-3),scale);
      const bool excluded=(value==1 && open_lower)||(value==2 && open_upper);
      TBox expected(3,excluded ? EMPTY : UNIVERSE);
      if (!excluded)expected.add_constraint(B==3);
      if (input!=expected || !input.OK())return false;
    }
  return true;
}
/*!
  @verifies PPL-SPEC-001022
*/
bool disjoint_nonunit_assignment_ranges_produce_literal_empty_preimages() {
  const Variable A(0),B(1);
  for (int scale : {2,3,-2,-3}) for (int value : {-2,4}) {
    TBox input=literal_box_preimage_frame(1,2);
    input.affine_preimage(A,scale*(B+value-3),scale);
    if (!input.is_empty() || input.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*!
  @verifies PPL-SPEC-001022
*/
bool invertible_signed_preimages_reverse_only_the_appropriate_endpoint_openness() {
  const Variable A(0),B(1);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true})
    for (int denominator : {2,-2}) {
      TBox input=literal_box_preimage_frame(-2,4,open_lower,open_upper);
      input.affine_preimage(A,-2*A+2*B,denominator);
      const TBox expected=denominator==2
        ? literal_box_preimage_frame(-1,5,open_upper,open_lower)
        : literal_box_preimage_frame(1,7,open_lower,open_upper);
      if (input!=expected || !input.OK())return false;
    }
  return true;
}
/*!
  @verifies PPL-SPEC-001022
*/
bool box_preimage_rejections_precede_empty_shortcuts_and_allow_identity_followups() {
  const Variable A(0);
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE})
    for (unsigned request : {0U,1U,2U}) {
      TBox input(dim,kind);const TBox before(input);bool caught=false;
      try {
        if (request==0)input.affine_preimage(A,A,0);
        else if (request==1)input.affine_preimage(Variable(dim),Linear_Expression(0));
        else input.affine_preimage(A,Variable(dim));
      }
      catch (const std::invalid_argument&) { caught=true; }
      if (!caught || input!=before || !input.OK())return false;
      if (dim!=0)input.affine_preimage(A,A);
      if (input!=before)return false;
    }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(copy_preimage_projects_old_target_axis);
  DO_TEST(offset_copy_preimage_preserves_source_halfspace);
  DO_TEST(self_translation_preimage_shifts_lower_bound);
  DO_TEST(constant_preimage_forgets_valid_target_bound);
  DO_TEST(reject_preimage_with_zero_denominator);
  DO_TEST(reject_preimage_expression_outside_space);
  DO_TEST(noninvertible_scaled_assignments_release_the_old_axis_and_keep_other_axes);
  DO_TEST(constant_assignment_preimages_respect_each_open_endpoint);
  DO_TEST(disjoint_nonunit_assignment_ranges_produce_literal_empty_preimages);
  DO_TEST(invertible_signed_preimages_reverse_only_the_appropriate_endpoint_openness);
  DO_TEST(box_preimage_rejections_precede_empty_shortcuts_and_allow_identity_followups);
END_MAIN
