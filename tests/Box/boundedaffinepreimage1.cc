/* Test Box::bounded_affine_preimage().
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

// Check only after the preimage, so querying does not normalize the input cache.
/*!
  @verifies PPL-SPEC-001028
*/
bool
cached_preimage_matches(const Rational_Box& actual,
                        const Rational_Box& expected) {
  print_constraints(actual, "*** bounded preimage after cache history ***");
  print_constraints(expected, "*** literal preimage ***");
  return actual.OK() && actual == expected;
}

// The public reduction leaves the target interval empty. Query only a copy:
// the original is still passed directly from its producer to the preimage.
/*!
  @verifies PPL-SPEC-001028
*/
bool
latent_empty_target_preimage_nonzero_updates() {
  const Variable A(0), B(1);
  for (const int d : {1, -2}) {
    Rational_Box actual(2);
    actual.add_constraint(2*A == 1);
    actual.add_constraint(B == 4);
    actual.drop_some_non_integer_points();
    Rational_Box queried_copy(actual);
    if (!actual.OK() || !queried_copy.is_empty())
      return false;
    actual.bounded_affine_preimage(A, d*(A - 2), d*(A + 2), d);
    if (!cached_preimage_matches(actual, Rational_Box(2, EMPTY)))
      return false;
  }
  return true;
}

// A constant interval cannot create predecessors of an empty postcondition.
/*!
  @verifies PPL-SPEC-001028
*/
bool
latent_empty_target_preimage_constant_updates() {
  const Variable A(0), B(1);
  for (const int d : {1, -2}) {
    Rational_Box actual(2);
    actual.add_constraint(2*A == 1);
    actual.add_constraint(B == 4);
    actual.drop_some_non_integer_points();
    Rational_Box queried_copy(actual);
    if (!actual.OK() || !queried_copy.is_empty())
      return false;
    actual.bounded_affine_preimage(A, Linear_Expression(-d),
                                  Linear_Expression(2*d), d);
    if (!cached_preimage_matches(actual, Rational_Box(2, EMPTY)))
      return false;
  }
  return true;
}

// The empty interval can belong to an unchanged coordinate instead of A.
/*!
  @verifies PPL-SPEC-001028
*/
bool
latent_empty_frame_preimage_preserves_bottom() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool constant : {false, true}) {
      Rational_Box actual(3);
      actual.add_constraint(A >= 1);
      actual.add_constraint(A <= 2);
      actual.add_constraint(2*B == 1);
      actual.add_constraint(C == 7);
      actual.drop_some_non_integer_points(Variables_Set(B));
      Rational_Box queried_copy(actual);
      if (!actual.OK() || !queried_copy.is_empty())
        return false;
      if (constant)
        actual.bounded_affine_preimage(A, Linear_Expression(-d),
                                      Linear_Expression(2*d), d);
      else
        actual.bounded_affine_preimage(A, d*(A - 2), d*(A + 2), d);
      if (!cached_preimage_matches(actual, Rational_Box(3, EMPTY)))
        return false;
    }
  }
  return true;
}

// Both construction and a public emptiness query can certify an empty input.
/*!
  @verifies PPL-SPEC-001028
*/
bool
certified_empty_bounded_preimages() {
  const Variable A(0), B(1);
  for (const bool reduced : {false, true}) {
    for (const int d : {1, -2}) {
      for (const bool constant : {false, true}) {
        Rational_Box actual(2, reduced ? UNIVERSE : EMPTY);
        if (reduced) {
          actual.add_constraint(2*A == 1);
          actual.add_constraint(B == 4);
          actual.drop_some_non_integer_points();
        }
        if (!actual.is_empty())
          return false;
        if (constant)
          actual.bounded_affine_preimage(A, Linear_Expression(-d),
                                        Linear_Expression(2*d), d);
        else
          actual.bounded_affine_preimage(A, d*(A - 2), d*(A + 2), d);
        if (!cached_preimage_matches(actual, Rational_Box(2, EMPTY)))
          return false;
      }
    }
  }
  return true;
}

// [A-2,A+2] meets [1,2] exactly for -1<=A<=4. A constant [-1,2]
// intersects the output for every old A. The other coordinates are unchanged.
/*!
  @verifies PPL-SPEC-001028
*/
bool
certified_nonempty_bounded_preimages() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool constant : {false, true}) {
      Rational_Box actual(3);
      actual.add_constraint(A >= 1);
      actual.add_constraint(A <= 2);
      actual.add_constraint(B >= 4);
      actual.add_constraint(B <= 6);
      actual.add_constraint(C == 7);
      if (actual.is_empty())
        return false;
      Rational_Box expected(3);
      expected.add_constraint(B >= 4);
      expected.add_constraint(B <= 6);
      expected.add_constraint(C == 7);
      if (constant)
        actual.bounded_affine_preimage(A, Linear_Expression(-d),
                                      Linear_Expression(2*d), d);
      else {
        expected.add_constraint(A >= -1);
        expected.add_constraint(A <= 4);
        actual.bounded_affine_preimage(A, d*(A - 2), d*(A + 2), d);
      }
      if (!cached_preimage_matches(actual, expected))
        return false;
    }
  }
  return true;
}

// The reduction changes [1/2,7/2] to [1,3] and invalidates its certificate.
// [A-1,A+1] meets [1,3] iff 0<=A<=4; constant [1,2] allows every old A.
/*!
  @verifies PPL-SPEC-001028
*/
bool
uncertified_nonempty_bounded_preimages() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool constant : {false, true}) {
      Rational_Box actual(3);
      actual.add_constraint(2*A >= 1);
      actual.add_constraint(2*A <= 7);
      actual.add_constraint(B >= 4);
      actual.add_constraint(B <= 6);
      actual.add_constraint(C == 7);
      actual.drop_some_non_integer_points();
      Rational_Box queried_copy(actual);
      if (!actual.OK() || queried_copy.is_empty())
        return false;
      Rational_Box expected(3);
      expected.add_constraint(B >= 4);
      expected.add_constraint(B <= 6);
      expected.add_constraint(C == 7);
      if (constant)
        actual.bounded_affine_preimage(A, Linear_Expression(d),
                                      Linear_Expression(2*d), d);
      else {
        expected.add_constraint(A >= 0);
        expected.add_constraint(A <= 4);
        actual.bounded_affine_preimage(A, d*(A - 1), d*(A + 1), d);
      }
      if (!cached_preimage_matches(actual, expected))
        return false;
    }
  }
  return true;
}

// Affine image variable is neither expression, denominator 1.
/*!
  @verifies PPL-SPEC-001028
*/
bool
other_axis_update_interval_matches_polyhedral_preimage() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(x, y, y+1);
  ph.bounded_affine_preimage(x, y, y+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.bounded_affine_preimage(x, y, y+1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph.bounded_affine_preimage("
                    "x, y, y+1)) ***");

  return ok;
}

// Affine preimage variable is in the lb_expr but not the ub_expr;
// negative denominator.

// The upper update endpoint can meet B' >= -2 only if 4*A - 2*C <= 3.
// With C <= 1 this yields A <= 5/4. B, D and E remain unrestricted, since
// a sufficiently small old B makes the lower endpoint at most -2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_endpoint_derives_fractional_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(B <= 0);
  box.add_constraint(B >= -2);
  box.add_constraint(C <= 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(B, 3*E - 5*D + A - 3*B, 4*A -2*C + 3, -3);
  ph.bounded_affine_preimage(B, 3*E - 5*D + A - 3*B, 4*A -2*C + 3, -3);

  Rational_Box known_result(5);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(4*A <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_preimage(B, "
                    "3*E - 5*D + A - 3*B, 4*A - 2*C + 3, -3) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph.bounded_affine_preimage(B, "
                    "3*E - 5*D + A - 3*B, 4*A - 2*C + 3, -3)) ***");

  return ok;
}

// Affine preimage variable is in lb_expr but not ub_expr, negative
// denominator.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_fixed_target_matches_polyhedral_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C == 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(C, 3*D - E, 2*C + 1, -5);
  ph.bounded_affine_preimage(C, 3*D - E, 2*C + 1, -5);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.bounded_affine_preimage(C, "
                    "3*D - E, 2*C + 1, -5) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage(C, "
                    "3*D - E, 2*C + 1, -5) ***");

  return ok;
}

// Affine preimage variable is in ub_expr but not lb_expr, positive
// denominator and negative coefficient for the transformed variable.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_self_lower_endpoint_matches_polyhedral_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 15);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(B, -B - 2, 7*D - E + 5, 3);
  ph.bounded_affine_preimage(B, -B - 2, 7*D - E + 5, 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.bounded_affine_preimage(B, "
                    "-B - 2, 7*D - E + 5, 3) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage(B, "
                    "-B - 2, 7*D - E + 5, 3) ***");

  return ok;
}

// Affine preimage variable is in ub_expr but not lb_expr, negative
// denominator and negative coefficient for the transformed variable.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_self_interval_matches_polyhedral_preimage() {
  Variable A(0);

  TBox box(1);
  box.add_constraint(A <= 4);
  box.add_constraint(A >= -6);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(A, A - 3, A, -1);
  ph.bounded_affine_preimage(A, A - 3, A, -1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.bounded_affine_preimage(A, "
                    "A - 3, A, -1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage(A, "
                    "A - 3, A, -1) ***");

  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box, and negative coefficient for the
// transformed variable.
/*!
  @verifies PPL-SPEC-001028
*/
bool
two_negative_self_endpoints_match_polyhedral_preimage() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x >= 0);
  box.add_constraint(y <= 2);
  box.add_constraint(y >= -1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.bounded_affine_preimage(x, -2*x + 1, -2*x + 2);
  ph.bounded_affine_preimage(x, -2*x + 1, -2*x + 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "x, -2*x+1, -2*x+2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, -2*x+1, -2*x+2) ***");

  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box, negative denominator.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_sum_preimage_matches_polyhedral_oracle() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x >= 0);
  box.add_constraint(y <= 2);
  box.add_constraint(y >= -1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);
  box.bounded_affine_preimage(x, x + y, x + y, -1);
  ph.bounded_affine_preimage(x, x + y, x + y, -1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "x, -2*x+y+1, -2*x+y+1, -1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, -2*x+y+1, -2*x+y+1, -1) ***");

  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box, lower bound is open.
/*!
  @verifies PPL-SPEC-001028
*/
bool
open_postcondition_with_two_self_endpoints_matches_oracle() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x > 0);
  box.add_constraint(y <= 3);
  box.add_constraint(y >= -8);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);
  box.bounded_affine_preimage(x, -2*x + y, -2*x + 2*y + 1);
  ph.bounded_affine_preimage(x, -2*x + y, -2*x + 2*y + 1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "x, -2*x+y, -2*x+2*y+1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, -2*x+y, -2*x+2*y+1) ***");

  return ok;
}

/*!
  \brief Affine preimage variable is in both expressions, the ub_expr has a
    maximum value but the lb_expr has no minimum, negative denominator.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
inverted_translated_endpoints_match_negative_denominator_oracle() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(10*x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);
  box.bounded_affine_preimage(x, x + 5, x + 4, -1);
  ph.bounded_affine_preimage(x, x + 5, x + 4, -1);

  bool ok = check_result(box, Rational_Box(ph),
                         "2.84e-07", "2.84e-07", "2.84e-07");

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "x, x + 5, x + 4, -1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, x + 5, x + 4, -1) ***");

  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr has
// a maximum value (which is open) but the lb_expr has no minimum
// Negative coefficient for the transformed variable and negative
// denominator.
/*!
  @verifies PPL-SPEC-001028
*/
bool
negative_self_endpoints_preserve_strict_postcondition() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x < 2);
  box.add_constraint(x > 0);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);
  box.bounded_affine_preimage(x, -x + 5, -x + 4, -1);
  ph.bounded_affine_preimage(x, -x + 5, -x + 4, -1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "x, -x + 5, x + 4, -1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, -x + 5, x + 4, -1) ***");
  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr has a
// maximum value but the lb_expr has no minimum. Box is closed
// and the affine preimage has a denominator > 1.
/*!
  @verifies PPL-SPEC-001028
*/
bool
scaled_other_axis_copy_matches_polyhedral_preimage() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);
  box.bounded_affine_preimage(y, 2*x, 2*x, 2);
  ph.bounded_affine_preimage(y, 2*x, 2*x, 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.bounded_affine_preimage("
                    "y, 2*x, 2*x, 2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "y, 2*x, 2*x, 2) ***");

  return ok;
}

// Affine preimage variable is in both expressions, the ub_expr has a
// maximum value but the lb_expr has no minimum. Box is not closed
// and the affine preimage has a denominator > 1.
/*!
  @verifies PPL-SPEC-001028
*/
bool
unequal_self_slopes_preserve_open_fractional_preimage() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x < 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);
  box.bounded_affine_preimage(x, 2*x - 2, 5*x + 2, 2);
  ph.bounded_affine_preimage(x, 2*x - 2, 5*x + 2, 2);

  bool ok = check_result(box, Rational_Box(ph),
                         "3.98e-08", "3.98e-08", "3.98e-08");

  print_constraints(box,
                    "*** box .bounded_affine_preimage("
                    "x, 2*x-2, 5*x+2, 2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).bounded_affine_preimage("
                    "x, 2*x-2, 5*x+2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001028
*/
bool
reject_upper_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);
  box.add_constraint(x >= 1);

  try {
    // This is an incorrect use of the method
    // Box::bounded_affine_preimage(v, lb_expr, ub_expr, d): it is
    // illegal to apply it to an expression whose space dimension is
    // greater than the box's space dimension.
    box.bounded_affine_preimage(y, x, z);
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
  @verifies PPL-SPEC-001028
*/
bool
reject_lower_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);
  box.add_constraint(x >= 1);

  try {
    // This is an incorrect use of the method
    // Box::bounded_affine_preimage(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the box's space dimension.
    box.bounded_affine_preimage(y, z, x);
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
  @verifies PPL-SPEC-001028
*/
bool
reject_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x >= 1);

  try {
    // This is an incorrect use of the method
    // Box::bounded_affine_preimage(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    box.bounded_affine_preimage(x, Linear_Expression(0), x + 1, d);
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
  @verifies PPL-SPEC-001028
*/
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TBox box(1);
  box.add_constraint(x >= 1);

  try {
    // This is an invalid used of the method
    // Box::bounded_affine_preimage(v, lb_expr, ub_epxr, d): it is illegal to
    // apply the method to a variable that is not in the space of
    // the polyhedron.
    box.bounded_affine_preimage(y, x + 1, Linear_Expression(8));
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


// All new endpoints are dyadic, so each configured interval type represents
// the independently calculated preimage exactly.
/*!
  @verifies PPL-SPEC-001028
*/
bool
literal_preimage_result(const TBox& actual, const Rational_Box& expected) {
  print_constraints(actual, "*** bounded preimage ***");
  print_constraints(expected, "*** independently calculated preimage ***");
  return actual.OK() && Rational_Box(actual) == expected;
}

// [A+1,A+3] meets (2,+infinity) precisely when A+3 > 2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
open_lower_halfline_translation() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(A > 2);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, A + 1, A + 3);
  Rational_Box expected(2);
  expected.add_constraint(A > -1);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  return literal_preimage_result(actual, expected);
}

// [-2*A+1,-2*A+3] meets [2,+infinity) iff A <= 1/2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
closed_lower_halfline_reflection() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(A >= 2);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, -2*A + 1, -2*A + 3);
  Rational_Box expected(2);
  expected.add_constraint(2*A <= 1);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  return literal_preimage_result(actual, expected);
}

// [A-1,A+1] meets (-infinity,3/2) precisely when A < 5/2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
open_upper_halfline_scaled_translation() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(2*A < 3);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, 2*A - 2, 2*A + 2, 2);
  Rational_Box expected(2);
  expected.add_constraint(2*A < 5);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  return literal_preimage_result(actual, expected);
}

// The negative denominator gives [A+2,A+4], which meets
// (-infinity,1/2] precisely when A <= -3/2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
closed_upper_halfline_negative_denominator() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(2*A <= 1);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, -2*A - 4, -2*A - 8, -2);
  Rational_Box expected(2);
  expected.add_constraint(2*A <= -3);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  return literal_preimage_result(actual, expected);
}

// With an unrestricted output coordinate, feasibility is just A-2 <= -A+2.
/*!
  @verifies PPL-SPEC-001028
*/
bool
unbounded_output_ordered_bounds() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, A - 2, -A + 2);
  Rational_Box expected(2);
  expected.add_constraint(A <= 2);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 1);
  return literal_preimage_result(actual, expected);
}

// For denominator -1, the lower endpoint exceeds the upper one for every A.
/*!
  @verifies PPL-SPEC-001028
*/
bool
unbounded_output_reversed_negative_bounds() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 1);
  actual.bounded_affine_preimage(A, 2*A + 1, 2*A + 3, -1);
  const Rational_Box expected(2, EMPTY);
  return literal_preimage_result(actual, expected);
}

// A' = A+B, A' >= 0 and 0 <= B < 1 admit precisely A > -1.
// Equality A=-1 would require the excluded supremum B=1.
/*!
  @verifies PPL-SPEC-001028
*/
bool
closed_output_excluded_rhs_supremum() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(A >= 0);
  actual.add_constraint(B >= 0);
  actual.add_constraint(B < 1);
  actual.bounded_affine_preimage(A, A + B, A + B);
  Rational_Box expected(2);
  expected.add_constraint(A > -1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B < 1);
  return literal_preimage_result(actual, expected);
}

// A' = A+B, A' <= 0 and -1 < B <= 0 admit precisely A < 1.
// Equality A=1 would require the excluded infimum B=-1.
/*!
  @verifies PPL-SPEC-001028
*/
bool
closed_output_excluded_rhs_infimum() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(A <= 0);
  actual.add_constraint(B > -1);
  actual.add_constraint(B <= 0);
  actual.bounded_affine_preimage(A, A + B, A + B);
  Rational_Box expected(2);
  expected.add_constraint(A < 1);
  expected.add_constraint(B > -1);
  expected.add_constraint(B <= 0);
  return literal_preimage_result(actual, expected);
}

// A scalar update is independent of the old value of A.  Constants outside
// the output interval have no predecessor, while B and C are frame variables.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_rejects_disjoint_scalar_values() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const int value : {0, 3}) {
      TBox actual(3);
      actual.add_constraint(A >= 1);
      actual.add_constraint(A <= 2);
      actual.add_constraint(B == 4);
      actual.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, Linear_Expression(d*value),
                                    Linear_Expression(d*value), d);
      if (!literal_preimage_result(actual, Rational_Box(3, EMPTY)))
        return false;
    }
  }
  return true;
}

// Every old A is allowed when an included scalar successor lies in [1,2].
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_forgets_target_and_preserves_frame() {
  const Variable A(0), B(1), C(2);
  Rational_Box expected(3);
  expected.add_constraint(B == 4);
  expected.add_constraint(C == 7);
  for (const int d : {1, -2}) {
    for (const int value : {1, 2}) {
      TBox actual(3);
      actual.add_constraint(A >= 1);
      actual.add_constraint(A <= 2);
      actual.add_constraint(B == 4);
      actual.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, Linear_Expression(d*value),
                                    Linear_Expression(d*value), d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// Endpoints excluded by (1,3) cannot be used as scalar successors; 2 can.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_respects_open_scalar_endpoints() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const int value : {1, 2, 3}) {
      TBox actual(3);
      actual.add_constraint(A > 1);
      actual.add_constraint(A < 3);
      actual.add_constraint(B == 4);
      actual.add_constraint(C == 7);
      Rational_Box expected(3, value == 2 ? UNIVERSE : EMPTY);
      if (value == 2) {
        expected.add_constraint(B == 4);
        expected.add_constraint(C == 7);
      }
      actual.bounded_affine_preimage(A, Linear_Expression(d*value),
                                    Linear_Expression(d*value), d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// A'=B transfers the output interval of A to B and forgets the old A.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_target_coefficient_transfers_closed_or_open_interval() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool open : {false, true}) {
      TBox actual(3);
      actual.add_constraint(open ? A > 1 : A >= 1);
      actual.add_constraint(open ? A < 2 : A <= 2);
      actual.add_constraint(B >= -1);
      actual.add_constraint(B <= 4);
      actual.add_constraint(C == 7);
      Rational_Box expected(3);
      expected.add_constraint(open ? B > 1 : B >= 1);
      expected.add_constraint(open ? B < 2 : B <= 2);
      expected.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, d*B, d*B, d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// [B-1,B+1] meets [1,2] iff 0<=B<=3; with (1,2), both are strict.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_target_coefficient_intersects_a_frame_dependent_interval() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool open : {false, true}) {
      TBox actual(3);
      actual.add_constraint(open ? A > 1 : A >= 1);
      actual.add_constraint(open ? A < 2 : A <= 2);
      actual.add_constraint(B >= -4);
      actual.add_constraint(B <= 4);
      actual.add_constraint(C == 7);
      Rational_Box expected(3);
      expected.add_constraint(open ? B > 0 : B >= 0);
      expected.add_constraint(open ? B < 3 : B <= 3);
      expected.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, d*(B - 1), d*(B + 1), d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// [A,B] meets [1,2] iff B>=1, A<=2 and A<=B.  Its box hull has
// A<=2 and 1<=B<=4; strict output endpoints make those first two strict.
/*!
  @verifies PPL-SPEC-001028
*/
bool
zero_upper_target_coefficient_and_nonzero_lower_coefficient() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool open : {false, true}) {
      TBox actual(3);
      actual.add_constraint(open ? A > 1 : A >= 1);
      actual.add_constraint(open ? A < 2 : A <= 2);
      actual.add_constraint(B >= 0);
      actual.add_constraint(B <= 4);
      actual.add_constraint(C == 7);
      Rational_Box expected(3);
      expected.add_constraint(open ? A < 2 : A <= 2);
      expected.add_constraint(open ? B > 1 : B >= 1);
      expected.add_constraint(B <= 4);
      expected.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, d*A, d*B, d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// [B,A] meets [1,2] iff A>=1, B<=2 and B<=A.  Its box hull has
// A>=1 and 0<=B<=2, with strict first and last bounds for output (1,2).
/*!
  @verifies PPL-SPEC-001028
*/
bool
zero_lower_target_coefficient_and_nonzero_upper_coefficient() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool open : {false, true}) {
      TBox actual(3);
      actual.add_constraint(open ? A > 1 : A >= 1);
      actual.add_constraint(open ? A < 2 : A <= 2);
      actual.add_constraint(B >= 0);
      actual.add_constraint(B <= 4);
      actual.add_constraint(C == 7);
      Rational_Box expected(3);
      expected.add_constraint(open ? A > 1 : A >= 1);
      expected.add_constraint(B >= 0);
      expected.add_constraint(open ? B < 2 : B <= 2);
      expected.add_constraint(C == 7);
      actual.bounded_affine_preimage(A, d*B, d*A, d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// For A'=B+C, B,C in [0,4], and output [1,2], the exact box hull is
// B,C in [0,2].  Opening the output endpoints excludes their upper bounds;
// each zero lower endpoint remains attainable using the other coordinate.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_target_coefficient_refines_two_frame_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  for (const int d : {1, -2}) {
    for (const bool open : {false, true}) {
      TBox actual(4);
      actual.add_constraint(open ? A > 1 : A >= 1);
      actual.add_constraint(open ? A < 2 : A <= 2);
      actual.add_constraint(B >= 0);
      actual.add_constraint(B <= 4);
      actual.add_constraint(C >= 0);
      actual.add_constraint(C <= 4);
      actual.add_constraint(D == 7);
      Rational_Box expected(4);
      expected.add_constraint(B >= 0);
      expected.add_constraint(open ? B < 2 : B <= 2);
      expected.add_constraint(C >= 0);
      expected.add_constraint(open ? C < 2 : C <= 2);
      expected.add_constraint(D == 7);
      actual.bounded_affine_preimage(A, d*(B + C), d*(B + C), d);
      if (!literal_preimage_result(actual, expected))
        return false;
    }
  }
  return true;
}

// With no output bound, only the update's ordering B<=-B restricts the frame.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_of_unbounded_output_keeps_ordering() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    TBox actual(3);
    actual.add_constraint(B >= -3);
    actual.add_constraint(B <= 3);
    actual.add_constraint(C == 7);
    Rational_Box expected(3);
    expected.add_constraint(B >= -3);
    expected.add_constraint(B <= 0);
    expected.add_constraint(C == 7);
    actual.bounded_affine_preimage(A, d*B, -d*B, d);
    if (!literal_preimage_result(actual, expected))
      return false;
  }
  return true;
}

// An empty postcondition has no predecessors, including for a scalar update.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_preserves_empty_input() {
  const Variable A(0);
  TBox actual(3, EMPTY);
  actual.bounded_affine_preimage(A, Linear_Expression(0), Linear_Expression(0));
  return literal_preimage_result(actual, Rational_Box(3, EMPTY));
}

// A scalar on a closed halfline boundary is feasible; the same boundary
// is excluded when that sole finite output endpoint is open.
/*!
  @verifies PPL-SPEC-001028
*/
bool
constant_preimage_respects_one_sided_open_endpoints() {
  const Variable A(0), B(1), C(2);
  for (const int d : {1, -2}) {
    for (const bool lower : {false, true}) {
      for (const bool open : {false, true}) {
        TBox actual(3);
        if (lower)
          actual.add_constraint(open ? A > 1 : A >= 1);
        else
          actual.add_constraint(open ? A < 1 : A <= 1);
        actual.add_constraint(B == 4);
        actual.add_constraint(C == 7);
        Rational_Box expected(3, open ? EMPTY : UNIVERSE);
        if (!open) {
          expected.add_constraint(B == 4);
          expected.add_constraint(C == 7);
        }
        actual.bounded_affine_preimage(A, Linear_Expression(d),
                                      Linear_Expression(d), d);
        if (!literal_preimage_result(actual, expected))
          return false;
      }
    }
  }
  return true;
}


} // namespace

BEGIN_MAIN
  DO_TEST(latent_empty_target_preimage_nonzero_updates);
  DO_TEST(latent_empty_target_preimage_constant_updates);
  DO_TEST(latent_empty_frame_preimage_preserves_bottom);
  DO_TEST(certified_empty_bounded_preimages);
  DO_TEST(certified_nonempty_bounded_preimages);
  DO_TEST(uncertified_nonempty_bounded_preimages);
  DO_TEST(other_axis_update_interval_matches_polyhedral_preimage);
  DO_TEST(negative_denominator_endpoint_derives_fractional_axis_bound);
  DO_TEST(negative_denominator_fixed_target_matches_polyhedral_preimage);
  DO_TEST(negative_self_lower_endpoint_matches_polyhedral_preimage);
  DO_TEST(negative_denominator_self_interval_matches_polyhedral_preimage);
  DO_TEST(two_negative_self_endpoints_match_polyhedral_preimage);
  DO_TEST(negative_denominator_sum_preimage_matches_polyhedral_oracle);
  DO_TEST(open_postcondition_with_two_self_endpoints_matches_oracle);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(inverted_translated_endpoints_match_negative_denominator_oracle, TBox);
  DO_TEST(negative_self_endpoints_preserve_strict_postcondition);
  DO_TEST(scaled_other_axis_copy_matches_polyhedral_preimage);
  DO_TEST(unequal_self_slopes_preserve_open_fractional_preimage);
  DO_TEST(reject_upper_expression_outside_space);
  DO_TEST(reject_lower_expression_outside_space);
  DO_TEST(reject_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(open_lower_halfline_translation);
  DO_TEST(closed_lower_halfline_reflection);
  DO_TEST(open_upper_halfline_scaled_translation);
  DO_TEST(closed_upper_halfline_negative_denominator);
  DO_TEST(unbounded_output_ordered_bounds);
  DO_TEST(unbounded_output_reversed_negative_bounds);
  DO_TEST(closed_output_excluded_rhs_supremum);
  DO_TEST(closed_output_excluded_rhs_infimum);
  DO_TEST(constant_preimage_rejects_disjoint_scalar_values);
  DO_TEST(constant_preimage_forgets_target_and_preserves_frame);
  DO_TEST(constant_preimage_respects_open_scalar_endpoints);
  DO_TEST(constant_target_coefficient_transfers_closed_or_open_interval);
  DO_TEST(constant_target_coefficient_intersects_a_frame_dependent_interval);
  DO_TEST(zero_upper_target_coefficient_and_nonzero_lower_coefficient);
  DO_TEST(zero_lower_target_coefficient_and_nonzero_upper_coefficient);
  DO_TEST(constant_target_coefficient_refines_two_frame_coordinates);
  DO_TEST(constant_preimage_of_unbounded_output_keeps_ordering);
  DO_TEST(constant_preimage_preserves_empty_input);
  DO_TEST(constant_preimage_respects_one_sided_open_endpoints);
END_MAIN
