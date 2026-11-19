/* Test Box::bounded_affine_image().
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

// Affine image variable is neither expression, denominator 1.
/*!
  @verifies PPL-SPEC-001027
*/
bool
equal_bounds_copy_axis() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(x, y, y);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(x, y, y) ***");

  return ok;
}

// Affine image variable is in neither ub_expr nor lb_expr, negative
// denominator.
/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_free_contributors_forget_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(B, 3*E - 5*D + A - 3*B, 4*A -2*C + 3, -3);

  Rational_Box known_result(5);
  known_result.add_constraint(A <= 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(B, "
                        "3*E - 5*D + A - 3*B, 4*A - 2*C + 3, -3) ***");

  return ok;
}

// Affine image variable is in lb_expr but not ub_expr, negative denominator.
/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_unbounded_self_endpoint_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(C, 3*D - E, 2*C + 1, -5);

  Rational_Box known_result(5);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(C, "
                        "3*D - E, 2*C + 1, -5) ***");

  return ok;
}

// Affine image variable is in ub_expr but not lb_expr, positive denominator.
/*!
  @verifies PPL-SPEC-001027
*/
bool
positive_denominator_unbounded_endpoints_forget_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A <= 0);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(B, -B - 2, 7*D - E + 5, 3);

  Rational_Box known_result(5);
  known_result.add_constraint(A <= 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(B, "
                        "-B - 2, 7*D - E + 5, 3) ***");

  return ok;
}

// Affine image variable is in ub_expr but not lb_expr, negative denominator.
/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_self_bound_retains_lower_endpoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable F(5);

  TBox box(6);
  box.add_constraint(A <= 4);
  box.add_constraint(A >= -6);
  box.add_constraint(B == 0);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(A, -A - 3, B - C + 6*D + F, -1);

  Rational_Box known_result(6);
  known_result.add_constraint(A >= -3);
  known_result.add_constraint(B == 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(A, "
                        "-A - 3, B - C + 6*D + F, -1) ***");

  return ok;
}

// Affine image variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box.
/*!
  @verifies PPL-SPEC-001027
*/
bool
equal_negative_self_bounds_enclose_coordinate_extrema() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x >= 0);
  box.add_constraint(y <= 2);
  box.add_constraint(y >= -1);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.bounded_affine_image(x, -2*x+y+1, -2*x+y+1) ***");

  return ok;
}

// Affine image variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box, negative denominator.
/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_equal_bounds_reverse_extrema() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x >= 0);
  box.add_constraint(y <= 2);
  box.add_constraint(y >= -1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);
  box.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1, -1);
  ph.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1, -1);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(x >= -3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.bounded_affine_image("
                    "x, -2*x+y+1, -2*x+y+1, -1) ***");
  print_constraints(ph,
                    "*** ph.bounded_affine_image("
                    "x, -2*x+y+1, -2*x+y+1, -1) ***");

  return ok;
}

// Affine image variable is in both expressions, the ub_expr and
// lb_expr are bounded by the box, lower is open.
/*!
  @verifies PPL-SPEC-001027
*/
bool
strict_old_lower_bound_opens_image_upper_endpoint() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(x > 0);
  box.add_constraint(y <= 2);
  box.add_constraint(y >= -1);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1);

  Rational_Box known_result(2);
  known_result.add_constraint(x < 3);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.bounded_affine_image("
                    "x, -2*x+y+1, -2*x+y+1) ***");

  return ok;
}

/*!
  \brief Affine image variable is in both expressions, the ub_expr has a
    maximum value but the lb_expr has no minimum, negative denominator.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_translation_creates_fractional_lower_bound() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(3*x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  box.bounded_affine_image(x, x + 4, x + 4, -1);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(3*x >= -14);

  bool ok = check_result(box, known_result, "3.18e-7", "3.18e-7", "3.18e-7");

  print_constraints(box,
                    "*** box.bounded_affine_image("
                    "x, x + 4, x + 4, -1) ***");

  return ok;
}

/*!
  \brief Affine image variable is in both expressions, the ub_expr has a
    maximum value (which is open) but the lb_expr has no minimum.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
strict_fractional_translation_preserves_open_endpoint() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(3*x < 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");
  box.bounded_affine_image(x, x + 4, x + 4);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(3*x < 14);

  bool ok = check_result(box, known_result, "3.18e-7", "3.18e-7", "3.18e-7");

  print_constraints(box,
                    "*** box.bounded_affine_image(x, x + 4, x + 4) ***");

  return ok;
}

// Affine image variable is in both expressions, the ub_expr has a
// maximum value but the lb_expr has no minimum. Box is closed
// and the affine image has a denominator > 1.
/*!
  @verifies PPL-SPEC-001027
*/
bool
scaled_equal_bounds_copy_closed_halfline() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(y, 2*x, 2*x, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.bounded_affine_image(y, 2*x, 2*x, 2) ***");

  return ok;
}

// Affine image variable is in both expressions, the ub_expr has a
// maximum value but the lb_expr has no minimum. Box is not closed
// and the affine image has a denominator > 1.
/*!
  @verifies PPL-SPEC-001027
*/
bool
scaled_equal_bounds_translate_open_halfline() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x < 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.bounded_affine_image(x, 2*x - 2, 2*x - 2, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(x < 1);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.bounded_affine_image(x, 2*x-2, 2*x-2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001027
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
    // Box::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the box's space dimension.
    box.bounded_affine_image(y, x, z);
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
  @verifies PPL-SPEC-001027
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
    // Box::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the box's space dimension.
    box.bounded_affine_image(y, z, x);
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
  @verifies PPL-SPEC-001027
*/
bool
reject_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x >= 1);

  try {
    // This is an incorrect use of the method
    // Box::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    box.bounded_affine_image(x, Linear_Expression(0), x + 1, d);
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
  @verifies PPL-SPEC-001027
*/
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TBox box(1);
  box.add_constraint(x >= 1);

  try {
    // This is an invalid used of the method
    // Box::bounded_affine_image(v, lb_expr, ub_epxr, d): it is illegal to
    // apply the method to a variable that is not in the space of
    // the polyhedron.
    box.bounded_affine_image(y, x + 1, Linear_Expression(8));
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
  @verifies PPL-SPEC-001027
*/
bool
scaling_unconstrained_axis_preserves_universe() {
  Variable x(0);

  TBox box(1);

  print_constraints(box, "*** box ***");
  box.bounded_affine_image(x, 3*x, 3*x);

  Rational_Box known_result(1);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.bounded_affine_image(x, 3*x, 3*x) ***");

  return ok;

}



// Construct the relation in a distinct pre/post space; neither the oracle
// nor its exact coordinate hull calls Box::bounded_affine_image.
/*!
  @verifies PPL-SPEC-001027
*/
bool
check_literal_tail_image(const Rational_Box& input,
                         const Linear_Expression& lower,
                         const Linear_Expression& upper,
                         const Coefficient& denominator,
                         const Rational_Box& projection,
                         const char* label) {
  const Variable A(0);
  const Variable post_A(3);
  const Rational_Box saved_input(input);
  const Linear_Expression saved_lower(lower);
  const Linear_Expression saved_upper(upper);
  NNC_Polyhedron relation(input);
  relation.add_space_dimensions_and_embed(1);
  if (denominator > 0) {
    relation.add_constraint(denominator*post_A >= lower);
    relation.add_constraint(denominator*post_A <= upper);
  }
  else {
    relation.add_constraint(denominator*post_A <= lower);
    relation.add_constraint(denominator*post_A >= upper);
  }
  Partial_Function post_dimensions;
  post_dimensions.insert(1, 1);
  post_dimensions.insert(2, 2);
  post_dimensions.insert(3, 0);
  relation.map_space_dimensions(post_dimensions);
  const Rational_Box exact_hull(relation, ANY_COMPLEXITY);
  const bool oracle = !relation.is_empty() && exact_hull == projection
    && relation.OK();
  TBox actual(input);
  actual.bounded_affine_image(A, lower, upper, denominator);
  const Rational_Box bounds(actual);
  const bool geometry = bounds == projection
    && NNC_Polyhedron(bounds).contains(relation);
  const bool invariants = actual.space_dimension() == 3 && actual.OK()
    && input == saved_input && input.OK()
    && lower.is_equal_to(saved_lower) && upper.is_equal_to(saved_upper);
  nout << label << ": oracle=" << oracle << " geometry=" << geometry
       << " invariants=" << invariants << std::endl;
  return oracle && geometry && invariants;
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
lower_bounded_closed_window() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(B >= 1);
  input.add_constraint(B <= 2);
  input.add_constraint(C == 7);
  Rational_Box projection(3);
  projection.add_constraint(2*A >= 1);
  projection.add_constraint(B >= 1);
  projection.add_constraint(B <= 2);
  projection.add_constraint(C == 7);
  // (A+B)/2 <= A' <= (A+B+2)/2 has the exact coordinate range [1/2,+inf).
  return check_literal_tail_image(input, A + B, A + B + 2,
                                  Coefficient(2), projection,
                                  "closed lower-bounded window");
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
lower_bounded_open_window() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A > 0);
  input.add_constraint(B >= 1);
  input.add_constraint(B <= 2);
  input.add_constraint(C == 7);
  Rational_Box projection(3);
  projection.add_constraint(2*A > 1);
  projection.add_constraint(B >= 1);
  projection.add_constraint(B <= 2);
  projection.add_constraint(C == 7);
  // The infimum 1/2 requires the excluded old value A=0.
  return check_literal_tail_image(input, A + B, A + B + 2,
                                  Coefficient(2), projection,
                                  "open lower-bounded window");
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_closed_tail() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(B >= 1);
  input.add_constraint(B <= 2);
  input.add_constraint(C == 7);
  Rational_Box projection(3);
  projection.add_constraint(2*A <= -1);
  projection.add_constraint(B >= 1);
  projection.add_constraint(B <= 2);
  projection.add_constraint(C == 7);
  // A'=-(A+B)/2 has the attained supremum -1/2 and no lower bound.
  return check_literal_tail_image(input, A + B, A + B,
                                  Coefficient(-2), projection,
                                  "negative denominator closed tail");
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_open_tail() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(B > 1);
  input.add_constraint(B <= 2);
  input.add_constraint(C == 7);
  Rational_Box projection(3);
  projection.add_constraint(2*A < -1);
  projection.add_constraint(B > 1);
  projection.add_constraint(B <= 2);
  projection.add_constraint(C == 7);
  // Openness of the donor's lower bound makes the new supremum unattained.
  return check_literal_tail_image(input, A + B, A + B,
                                  Coefficient(-2), projection,
                                  "negative denominator open tail");
}


/*!
  @verifies PPL-SPEC-001027
*/
bool
negative_denominator_window_witness() {
  const Variable A(0);
  const Variable B(1);
  const Variable post_A(2);
  Rational_Box input(2);
  input.add_constraint(A >= 0);
  input.add_constraint(B == 7);
  NNC_Polyhedron relation(input);
  relation.add_space_dimensions_and_embed(1);
  // (A+2)/(-2) <= A' <= A/(-2), with the signs reversed after
  // multiplication by the negative denominator.
  relation.add_constraint(-2*post_A <= A + 2);
  relation.add_constraint(-2*post_A >= A);
  NNC_Polyhedron witness(3);
  witness.add_constraint(A == 0);
  witness.add_constraint(B == 7);
  witness.add_constraint(post_A == 0);
  const bool feasible_witness = !witness.is_empty() && relation.contains(witness);
  Partial_Function post_dimensions;
  post_dimensions.insert(1, 1);
  post_dimensions.insert(2, 0);
  relation.map_space_dimensions(post_dimensions);
  Rational_Box expected(2);
  expected.add_constraint(A <= 0);
  expected.add_constraint(B == 7);
  const bool exact_oracle = !relation.is_empty()
    && Rational_Box(relation, ANY_COMPLEXITY) == expected;
  NNC_Polyhedron output_witness(2);
  output_witness.add_constraint(A == 0);
  output_witness.add_constraint(B == 7);
  TBox actual(input);
  actual.bounded_affine_image(A, A + 2, A, -2);
  const Rational_Box output(actual);
  const bool sound = NNC_Polyhedron(output).contains(relation)
    && !output_witness.is_empty()
    && NNC_Polyhedron(output).contains(output_witness);
  nout << "negative denominator window: feasible=" << feasible_witness
       << " exact_oracle=" << exact_oracle << " sound=" << sound
       << " literal_output=" << (output == expected) << std::endl;
  print_constraints(actual, "*** negative denominator bounded window ***");
  return feasible_witness && exact_oracle && sound && output == expected
    && actual.OK();
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
closed_finite_denominator_windows() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  input.add_constraint(B == 7);
  input.add_constraint(C == -3);
  Rational_Box positive(3);
  positive.add_constraint(A >= 0);
  positive.add_constraint(A <= 2);
  positive.add_constraint(B == 7);
  positive.add_constraint(C == -3);
  Rational_Box negative(3);
  negative.add_constraint(A >= -2);
  negative.add_constraint(A <= 0);
  negative.add_constraint(B == 7);
  negative.add_constraint(C == -3);
  // Old endpoints 0 and 2 attain the outer endpoints of both windows.
  const bool positive_ok
    = check_literal_tail_image(input, A, A + 2, Coefficient(2), positive,
                               "positive finite closed window");
  const bool negative_ok
    = check_literal_tail_image(input, A + 2, A, Coefficient(-2), negative,
                               "negative finite closed window");
  return positive_ok && negative_ok;
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
open_finite_denominator_windows() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A > 0);
  input.add_constraint(A < 2);
  input.add_constraint(B == 7);
  input.add_constraint(C == -3);
  Rational_Box positive(3);
  positive.add_constraint(A > 0);
  positive.add_constraint(A < 2);
  positive.add_constraint(B == 7);
  positive.add_constraint(C == -3);
  Rational_Box negative(3);
  negative.add_constraint(A > -2);
  negative.add_constraint(A < 0);
  negative.add_constraint(B == 7);
  negative.add_constraint(C == -3);
  // An outer endpoint would require an excluded old endpoint.
  const bool positive_ok
    = check_literal_tail_image(input, A, A + 2, Coefficient(2), positive,
                               "positive finite open window");
  const bool negative_ok
    = check_literal_tail_image(input, A + 2, A, Coefficient(-2), negative,
                               "negative finite open window");
  return positive_ok && negative_ok;
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
maximum_only_denominator_windows() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A <= 0);
  input.add_constraint(B == 7);
  input.add_constraint(C == -3);
  Rational_Box positive(3);
  positive.add_constraint(A <= 0);
  positive.add_constraint(B == 7);
  positive.add_constraint(C == -3);
  Rational_Box negative(3);
  negative.add_constraint(A >= 0);
  negative.add_constraint(B == 7);
  negative.add_constraint(C == -3);
  // With no old lower bound, the other image endpoint is unbounded.
  const bool positive_ok
    = check_literal_tail_image(input, A - 2, A, Coefficient(2), positive,
                               "positive maximum-only window");
  const bool negative_ok
    = check_literal_tail_image(input, A, A - 2, Coefficient(-2), negative,
                               "negative maximum-only window");
  return positive_ok && negative_ok;
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
minimum_only_open_denominator_windows() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(A > 0);
  input.add_constraint(B == 7);
  input.add_constraint(C == -3);
  Rational_Box positive(3);
  positive.add_constraint(A > 0);
  positive.add_constraint(B == 7);
  positive.add_constraint(C == -3);
  Rational_Box negative(3);
  negative.add_constraint(A < 0);
  negative.add_constraint(B == 7);
  negative.add_constraint(C == -3);
  // Zero is approached but cannot be attained with old A strictly positive.
  const bool positive_ok
    = check_literal_tail_image(input, A, A + 2, Coefficient(2), positive,
                               "positive minimum-only open window");
  const bool negative_ok
    = check_literal_tail_image(input, A + 2, A, Coefficient(-2), negative,
                               "negative minimum-only open window");
  return positive_ok && negative_ok;
}

/*!
  @verifies PPL-SPEC-001027
*/
bool
fully_unbounded_denominator_windows() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box input(3);
  input.add_constraint(B == 7);
  input.add_constraint(C == -3);
  // Any post value t is attained using old A=2t or old A=-2t.
  const bool positive_ok
    = check_literal_tail_image(input, A, A + 2, Coefficient(2), input,
                               "positive fully unbounded window");
  const bool negative_ok
    = check_literal_tail_image(input, A + 2, A, Coefficient(-2), input,
                               "negative fully unbounded window");
  return positive_ok && negative_ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(equal_bounds_copy_axis);
  DO_TEST(negative_denominator_free_contributors_forget_target);
  DO_TEST(negative_denominator_unbounded_self_endpoint_forgets_target);
  DO_TEST(positive_denominator_unbounded_endpoints_forget_target);
  DO_TEST(negative_denominator_self_bound_retains_lower_endpoint);
  DO_TEST(equal_negative_self_bounds_enclose_coordinate_extrema);
  DO_TEST(negative_denominator_equal_bounds_reverse_extrema);
  DO_TEST(strict_old_lower_bound_opens_image_upper_endpoint);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(negative_denominator_translation_creates_fractional_lower_bound, TBox);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(strict_fractional_translation_preserves_open_endpoint, TBox);
  DO_TEST(scaled_equal_bounds_copy_closed_halfline);
  DO_TEST(scaled_equal_bounds_translate_open_halfline);
  DO_TEST(reject_upper_expression_outside_space);
  DO_TEST(reject_lower_expression_outside_space);
  DO_TEST(reject_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(scaling_unconstrained_axis_preserves_universe);
  DO_TEST(lower_bounded_closed_window);
  DO_TEST(lower_bounded_open_window);
  DO_TEST(negative_denominator_closed_tail);
  DO_TEST(negative_denominator_open_tail);
  DO_TEST(negative_denominator_window_witness);
  DO_TEST(closed_finite_denominator_windows);
  DO_TEST(open_finite_denominator_windows);
  DO_TEST(maximum_only_denominator_windows);
  DO_TEST(minimum_only_open_denominator_windows);
  DO_TEST(fully_unbounded_denominator_windows);
END_MAIN
