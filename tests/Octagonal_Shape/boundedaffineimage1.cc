/* Test Octagonal_Shape::bounded_affine_image().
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
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001212
*/
bool
inverted_constant_update_interval_is_empty() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  oct.bounded_affine_image(A, Linear_Expression(7), Linear_Expression(3));

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 7, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
constant_update_interval_replaces_target_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 7);
  known_result.add_constraint(A >= 3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);

  oct.bounded_affine_image(A, Linear_Expression(3), Linear_Expression(7));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, 7) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
negative_denominator_preserves_inverted_interval_emptiness() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.bounded_affine_image(A, Linear_Expression(3), Linear_Expression(7), -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, 7, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
negative_denominator_reverses_constant_endpoints() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -7);
  known_result.add_constraint(A <= -3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);

  oct.bounded_affine_image(A, Linear_Expression(7), Linear_Expression(3), -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 7, 3, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
self_upper_endpoint_preserves_difference_upper_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 3);
  known_result.add_constraint(A <= 6);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(A - B <= 4);

  oct.bounded_affine_image(A, Linear_Expression(3), A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
inconsistent_negative_self_upper_endpoint_is_empty() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.bounded_affine_image(A, Linear_Expression(3), -A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, -A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
bounded_image_matches_intersection_of_relational_images() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  TOctagonal_Shape oct1 = oct;
  TOctagonal_Shape oct2 = oct;


  oct.bounded_affine_image(A, Linear_Expression(3), B+5);

  oct1.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(3));
  oct2.generalized_affine_image(A, LESS_OR_EQUAL, B+5);
  oct1.intersection_assign(oct2);

  bool ok = (oct == oct1);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, B+5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
negative_denominator_other_axis_endpoint_derives_sum_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -3);
  known_result.add_constraint(A <= 5);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(A + B <= 5);

  oct.bounded_affine_image(A, Linear_Expression(3), B-5, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 3, B-5, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
multivariate_self_upper_endpoint_bounds_difference() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(A <= 23);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(A - B <= 19);

  oct.bounded_affine_image(A, Linear_Expression(2), 4*A + 3*B - 5);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 2, 4*A + 3*B - 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
negative_denominator_multivariate_endpoint_bounds_sum() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(2*A <= 5);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(2*(A + B) <= 5);

  oct.bounded_affine_image(A, Linear_Expression(2), 4*A + 3*B - 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 2, "
                    "4*A + 3*B - 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
equal_multivariate_endpoints_enclose_affine_image() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -5);
  known_result.add_constraint(A <= 23);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(A - B <= 19);
  known_result.add_constraint(B - A <= 5);

  oct.bounded_affine_image(A, 4*A + 3*B - 5, 4*A + 3*B - 5);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 4*A + 3*B - 5, "
                    "4*A + 3*B - 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
self_lower_endpoint_and_constant_upper_refine_untouched_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(C <= 5);
  oct.add_constraint(C >= -1);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);
  oct.add_constraint(A - C <= 3);
  oct.add_constraint(B - C <= 7);
  oct.add_constraint(A - C >= 1);
  oct.add_constraint(B - C >= -8);


  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);

  known_result.add_constraint(A <= 9);
  known_result.add_constraint(A >= 4);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(C <= 3);
  known_result.add_constraint(C >= -1);
  known_result.add_constraint(C - B <= 1);

  oct.bounded_affine_image(A, 4*A + 4, Linear_Expression(9));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 4*A + 4, "
                    "9) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
other_axis_lower_endpoint_preserves_sum_geometry() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(C <= 5);
  oct.add_constraint(C >= -1);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);
  oct.add_constraint(A - C <= 3);
  oct.add_constraint(B - C <= 7);
  oct.add_constraint(A - C >= 1);
  oct.add_constraint(B - C >= -8);


  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 9);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(C <= 3);
  known_result.add_constraint(C >= -1);
  known_result.add_constraint(A - C >= 0);
  known_result.add_constraint(B - C >= -1);

  oct.bounded_affine_image(A, 4*C + 3, Linear_Expression(9));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, 4*C + 3, "
                    "9) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
equal_identity_bounds_preserve_octagon() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);

  oct.bounded_affine_image(A, A, A);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_image(A, A, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
reject_upper_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_image(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression having a
    // space dimension greater than the OS's space dimension.
    oct.bounded_affine_image(y, x, z);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
reject_lower_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_image(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression having a
    // space dimension greater than the OS's space dimension.
    oct.bounded_affine_image(y, z, x);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
reject_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_image(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    oct.bounded_affine_image(x, Linear_Expression(0), x + 1, d);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(1);
  oct.add_constraint(x >= 1);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::bounded_affine_image(v, lb_expr, ub_epxr, d):
    // it is illegal to apply this method to a variable
    // that is not in the space of the octagon.
    oct.bounded_affine_image(y, x + 1, Linear_Expression(8));
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001212
*/
enum Expected_Result {
  EXACT_IMAGE,
  EXACT_OCTAGONAL_HULL,
  ENCLOSURE
};

// Build the concrete image from the old/new-state relation, independently
// of the affine transformers.  Only the target needs a fresh coordinate:
// the other coordinates have the same value before and after the update.
/*!
  @verifies PPL-SPEC-001212
*/
bool
check_bounded_image(const TOctagonal_Shape& input, const Variable var,
                    const Linear_Expression& lb,
                    const Linear_Expression& ub, const int denominator,
                    const Octagonal_Shape<mpq_class>& expected,
                    const Expected_Result expectation = EXACT_IMAGE) {
  const dimension_type dim = input.space_dimension();
  C_Polyhedron reference(dim);
  reference.add_constraints(input.constraints());
  reference.add_space_dimensions_and_embed(1);
  const Variable fresh(dim);
  if (denominator > 0) {
    reference.add_constraint(denominator*fresh >= lb);
    reference.add_constraint(denominator*fresh <= ub);
  }
  else {
    reference.add_constraint(denominator*fresh <= lb);
    reference.add_constraint(denominator*fresh >= ub);
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i) {
    swap.insert(i, i == var.id() ? dim : i);
  }
  swap.insert(dim, var.id());
  reference.map_space_dimensions(swap);
  reference.remove_higher_space_dimensions(dim);

  TOctagonal_Shape result(input);
  result.bounded_affine_image(var, lb, ub, denominator);
  C_Polyhedron result_poly(dim);
  result_poly.add_constraints(result.constraints());
  C_Polyhedron expected_poly(dim);
  expected_poly.add_constraints(expected.constraints());
  const bool reference_ok = expectation == EXACT_IMAGE
    ? reference == expected_poly : expected_poly.contains(reference);
  const bool sound = result_poly.contains(reference);
  const bool precise = expectation == ENCLOSURE
    ? expected_poly.contains(result_poly)
    : Octagonal_Shape<mpq_class>(result) == expected;

  using IO_Operators::operator<<;
  nout << "bounded image of variable " << var.id()
       << ": [" << lb << ", " << ub << "] / " << denominator << endl;
  if (!reference_ok || !sound || !precise) {
    nout << "reference_ok = " << reference_ok
         << ", sound = " << sound << ", precise = " << precise << endl;
    print_constraints(input, "*** input ***");
    print_constraints(reference, "*** exact relation image ***");
    print_constraints(result, "*** computed image ***");
    print_constraints(expected, "*** expected image or enclosure ***");
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
signed_other_axis_band_preserves_untouched_correlations() {
  // Overwriting v forgets v = w + 1, while preserving the correlation
  // between w and z.  Both new bounds are exactly octagonal.
  const std::array<dimension_type, 2> target_ids = {{0, 2}};
  const std::array<int, 2> signs = {{-1, 1}};
  const std::array<int, 2> denominators = {{1, -2}};
  for (const dimension_type target_id : target_ids) {
    const Variable v(target_id);
    const Variable w(2 - target_id);
    const Variable z(1);
    TOctagonal_Shape input(3);
    input.add_constraint(v - w == 1);
    input.add_constraint(w >= -2);
    input.add_constraint(w <= 2);
    input.add_constraint(z - w >= 1);
    input.add_constraint(z - w <= 3);
    for (const int sign : signs) {
      Octagonal_Shape<mpq_class> expected(3);
      expected.add_constraint(w >= -2);
      expected.add_constraint(w <= 2);
      expected.add_constraint(z - w >= 1);
      expected.add_constraint(z - w <= 3);
      expected.add_constraint(v - sign*w >= 1);
      expected.add_constraint(v - sign*w <= 3);
      for (const int d : denominators) {
        if (!check_bounded_image(input, v, d*(sign*w + 1),
                                 d*(sign*w + 3), d, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
self_referential_band_uses_old_target_offset() {
  const Variable v(0);
  const Variable w(1);
  // Keep a trailing unconstrained dimension as well as the old v = w + 1.
  TOctagonal_Shape input(3);
  input.add_constraint(v - w == 1);
  input.add_constraint(w >= -2);
  input.add_constraint(w <= 2);
  const std::array<int, 2> signs = {{-1, 1}};
  const std::array<int, 2> denominators = {{2, -2}};
  for (const int sign : signs) {
    // Substituting the old v = w + 1 gives the band with bounds
    // sign + 1 and sign + 3 on v - sign*w.
    Octagonal_Shape<mpq_class> expected(3);
    expected.add_constraint(w >= -2);
    expected.add_constraint(w <= 2);
    expected.add_constraint(v - sign*w >= sign + 1);
    expected.add_constraint(v - sign*w <= sign + 3);
    for (const int d : denominators) {
      if (!check_bounded_image(input, v, d*(sign*v + 1),
                               d*(sign*v + 3), d, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
correlated_multivariate_bounds_respect_interval_precision_floor() {
  const Variable p(0);
  const Variable v(1);
  const Variable q(2);
  TOctagonal_Shape input(3);
  input.add_constraint(p >= -2);
  input.add_constraint(p <= 2);
  input.add_constraint(q >= -2);
  input.add_constraint(q <= 2);
  input.add_constraint(p - q >= -1);
  input.add_constraint(p - q <= 1);

  // The independent interval estimate (3*(-2) - 2 + 2)/2 = -3
  // is a precision floor, not the best bound for this correlated input.
  // The exact relation image must still be contained in the result.
  Octagonal_Shape<mpq_class> expected(input);
  expected.add_constraint(v >= -3);
  expected.add_constraint(v <= 6);
  const std::array<int, 2> signs = {{-1, 1}};
  for (const int sign : signs) {
    if (!check_bounded_image(input, v, sign*(3*p - q + 2),
                             Linear_Expression(sign*12), sign*2,
                             expected, ENCLOSURE)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
single_free_contributor_preserves_sum_or_difference_band() {
  // One unbounded contributor can still give an octagonal difference or
  // sum bound.  z = 0 attains the lower bound, and the upper bound is
  // attainable for every z in [0, 2].  All other forms involving v or w
  // are unbounded, so the stated octagon is the exact octagonal hull.
  const std::array<dimension_type, 2> target_ids = {{0, 2}};
  const std::array<int, 2> signs = {{-1, 1}};
  const std::array<int, 2> denominators = {{2, -2}};
  for (const dimension_type target_id : target_ids) {
    const Variable v(target_id);
    const Variable w(2 - target_id);
    const Variable z(1);
    TOctagonal_Shape input(3);
    input.add_constraint(v - w == 1);
    input.add_constraint(z >= 0);
    input.add_constraint(z <= 2);
    for (const int sign : signs) {
      Octagonal_Shape<mpq_class> expected(3);
      expected.add_constraint(z >= 0);
      expected.add_constraint(z <= 2);
      expected.add_constraint(v - sign*w >= 1);
      expected.add_constraint(v - sign*w <= 6);
      for (const int d : denominators) {
        if (!check_bounded_image(input, v, d*(sign*w + 2*z + 1),
                                 d*(sign*w + 6), d, expected,
                                 EXACT_OCTAGONAL_HULL)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
unrepresentable_free_slopes_forget_only_target_bounds() {
  const Variable v(0);
  const Variable z(1);
  const Variable w(2);
  TOctagonal_Shape input(3);
  input.add_constraint(z >= 0);
  input.add_constraint(z <= 2);
  Octagonal_Shape<mpq_class> expected(input);
  const std::array<int, 2> signs = {{-1, 1}};
  for (const int sign : signs) {
    // An unbounded old target can realize every new target value.
    if (!check_bounded_image(input, v, sign*v + 2*z + 1,
                             sign*v + 2*z + 3, 1, expected)) {
      return false;
    }
    // With slope +/-2, all octagonal forms involving v or w are
    // unbounded.  Only the bounds on z belong to the octagonal hull.
    if (!check_bounded_image(input, v, 2*sign*w + 2*z + 1,
                             2*sign*w + 2*z + 3, 1, expected,
                             EXACT_OCTAGONAL_HULL)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
unbounded_cancellation_preserves_untouched_equalities() {
  const Variable a(0);
  const Variable b(1);
  const Variable c(2);
  const Variable d(3);
  const Variable v(4);
  TOctagonal_Shape input(5);
  input.add_constraint(a == b);
  input.add_constraint(c == d);

  // Correlations cancel four individually unbounded contributors.
  // The exact image restricts v to [5, 8] and must be contained in the
  // result.  An approximation need not discover the cancellation, but
  // must retain the upper bound and the equalities between coordinates
  // that were not overwritten.
  Octagonal_Shape<mpq_class> expected(input);
  expected.add_constraint(v <= 8);
  return check_bounded_image(input, v, a - b + c - d + 5,
                             Linear_Expression(8), 1, expected, ENCLOSURE);
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
bounded_image_preserves_empty_input() {
  // A dimension-valid relation cannot add states to an empty input.
  const Variable a(0);
  const Variable v(1);
  const Variable b(2);
  const TOctagonal_Shape input(3, EMPTY);
  const Octagonal_Shape<mpq_class> expected(3, EMPTY);
  return check_bounded_image(input, v, -2*(a - b + 1),
                             -2*(a - b + 3), -2, expected);
}

/*!
  @verifies PPL-SPEC-001212
*/
bool
reflected_self_band_uses_unbounded_old_equalities() {
  const Variable w(0);
  const Variable v(1);
  const Variable z(2);
  // All three variables are unbounded; the fourth stays unconstrained.
  TOctagonal_Shape input(4);
  input.add_constraint(v - w == 1);
  input.add_constraint(v + z == 3);
  const std::array<std::array<int, 2>, 3> intervals
    = {{{{-3, -1}}, {{2, 2}}, {{3, 1}}}};
  const std::array<int, 2> denominators = {{3, -3}};
  for (const auto& interval : intervals) {
    const int lower = interval[0];
    const int upper = interval[1];
    Octagonal_Shape<mpq_class> expected(4, lower > upper ? EMPTY : UNIVERSE);
    if (lower <= upper) {
      // Substitution of the old equalities gives the exact reflected
      // band, including a singleton offset.  Reversed bounds are empty.
      expected.add_constraint(w + z == 2);
      expected.add_constraint(v + w >= lower - 1);
      expected.add_constraint(v + w <= upper - 1);
      expected.add_constraint(v - z >= lower - 3);
      expected.add_constraint(v - z <= upper - 3);
    }
    for (const int d : denominators) {
      if (!check_bounded_image(input, v, d*(-v + lower),
                               d*(-v + upper), d, expected)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(inverted_constant_update_interval_is_empty);
  DO_TEST(constant_update_interval_replaces_target_bounds);
  DO_TEST(negative_denominator_preserves_inverted_interval_emptiness);
  DO_TEST(negative_denominator_reverses_constant_endpoints);
  DO_TEST(self_upper_endpoint_preserves_difference_upper_bound);
  DO_TEST(inconsistent_negative_self_upper_endpoint_is_empty);
  DO_TEST(bounded_image_matches_intersection_of_relational_images);
  DO_TEST(negative_denominator_other_axis_endpoint_derives_sum_bound);
  DO_TEST(multivariate_self_upper_endpoint_bounds_difference);
  DO_TEST(negative_denominator_multivariate_endpoint_bounds_sum);
  DO_TEST(equal_multivariate_endpoints_enclose_affine_image);
  DO_TEST(self_lower_endpoint_and_constant_upper_refine_untouched_axes);
  DO_TEST(other_axis_lower_endpoint_preserves_sum_geometry);
  DO_TEST(equal_identity_bounds_preserve_octagon);
  DO_TEST(reject_upper_expression_outside_space);
  DO_TEST(reject_lower_expression_outside_space);
  DO_TEST(reject_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(signed_other_axis_band_preserves_untouched_correlations);
  DO_TEST(self_referential_band_uses_old_target_offset);
  DO_TEST(correlated_multivariate_bounds_respect_interval_precision_floor);
  DO_TEST(single_free_contributor_preserves_sum_or_difference_band);
  DO_TEST(unrepresentable_free_slopes_forget_only_target_bounds);
  DO_TEST(unbounded_cancellation_preserves_untouched_equalities);
  DO_TEST(bounded_image_preserves_empty_input);
  DO_TEST(reflected_self_band_uses_unbounded_old_equalities);
END_MAIN
