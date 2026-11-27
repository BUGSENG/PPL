/* Test BD_Shape::bounded_affine_image().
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

/*! @verifies PPL-SPEC-001117 */
bool
equal_bounds_copy_axis() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(x, y, y);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(x, y, y) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
equal_bounds_translate_self() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(x, x + 4, x + 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y <= 7);
  known_result.add_constraint(x <= 6);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(x, x + 4, x + 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
equal_constant_bounds_fix_target() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(x, Linear_Expression(4), Linear_Expression(4));

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x == 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(x, 4, 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
equal_identity_bounds_preserve_shape() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.bounded_affine_image(x, x, x);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(x, x, x) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
scaled_equal_bounds_translate_self() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(x, 2*x - 2, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.bounded_affine_image(x, 2*x-2, 2*x-2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
scaled_equal_bounds_copy_axis() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(y, 2*x, 2*x, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y - x == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(y, 2*x, 2*x, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
equal_negative_self_bounds_preserve_difference_interval() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(x, -2*x + y + 1, -2*x + y + 1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);
  known_result.add_constraint(x - y <= 1);
  known_result.add_constraint(x - y >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.bounded_affine_image(x, -2*x+y+1, -2*x+y+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
constant_lower_bound_survives_unbounded_upper_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A - B <= 0);
  bds.add_constraint(B - C == 2);
  bds.add_constraint(C - A <= -2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(B, Linear_Expression(-1), D + E);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(A - C == 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(B >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.bounded_affine_image(B, -1, D + E) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
self_upper_expression_retains_finite_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(C, 3*D - E, 2*C + 1, 5);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(5*C <= 7);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(bds,
                    "*** bds.bounded_affine_image(C, "
                    "3*D - E, 2*C + 1, 5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
negative_self_lower_expression_retains_finite_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable F(5);

  TBD_Shape bds(6);
  bds.add_constraint(A <= 4);
  bds.add_constraint(A >= -6);
  bds.add_constraint(B == 0);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(A, -A - 3, B - C + 6*D + F);

  BD_Shape<mpq_class> known_result(6);
  known_result.add_constraint(A >= -7);
  known_result.add_constraint(B == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.bounded_affine_image(A, "
                    "-A - 3, B - C + 6*D + F) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
fractional_negative_self_lower_bound_is_preserved() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(B, -B - 2, 7*D - E + 5, 3);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(B >= -1);
  known_result.add_constraint(C - A <= 2);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.bounded_affine_image(B, "
                    "-B - 2, 7*D - E + 5, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
negative_denominator_unbounded_expressions_forget_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.bounded_affine_image(B, 3*E - 5*D + A - 3*B, 4*A -2*C + 3, -3);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C - A <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.bounded_affine_image(B, "
                    "3*E - 5*D + A - 3*B, 4*A - 2*C + 3, -3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001117 */
bool
reject_upper_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the BDS's space dimension.
    bds.bounded_affine_image(y, x, z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001117 */
bool
reject_lower_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the BDS's space dimension.
    bds.bounded_affine_image(y, z, x);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001117 */
bool
reject_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::bounded_affine_image(v, lb_expr, ub_expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    bds.bounded_affine_image(x, Linear_Expression(0), x + 1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001117 */
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(1);
  bds.add_constraint(x >= 1);

  try {
    // This is an invalid used of the method
    // BD_Shape::bounded_affine_image(v, lb_expr, ub_epxr, d): it is illegal to
    // apply the method to a variable that is not in the space of
    // the polyhedron.
    bds.bounded_affine_image(y, x + 1, Linear_Expression(8));
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


// Build the relation with a fresh target coordinate, then existentially
// remove the old target.  No affine transformer is used by the oracle.
// An exact result is required only where it is representable; otherwise
// the envelope records bounds that must survive the approximation.
/*! @verifies PPL-SPEC-001117 */
bool
check_bounded_image(const TBD_Shape& input, const Variable var,
                    const Linear_Expression& lower,
                    const Linear_Expression& upper, const int denominator,
                    const C_Polyhedron& envelope, const bool exact) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  TBD_Shape result(input);
  const dimension_type dim = input.space_dimension();
  C_Polyhedron reference(dim);
  reference.add_constraints(input.constraints());
  reference.add_space_dimensions_and_embed(1);
  const Variable fresh(dim);
  if (denominator > 0) {
    reference.add_constraint(denominator*fresh >= lower);
    reference.add_constraint(denominator*fresh <= upper);
  }
  else {
    reference.add_constraint(denominator*fresh <= lower);
    reference.add_constraint(denominator*fresh >= upper);
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i) {
    swap.insert(i, i == var.id() ? dim : i);
  }
  swap.insert(dim, var.id());
  reference.map_space_dimensions(swap);
  reference.remove_higher_space_dimensions(dim);

  result.bounded_affine_image(var, lower, upper, denominator);
  C_Polyhedron actual(dim);
  actual.add_constraints(result.constraints());
  const bool reference_ok = exact ? reference == envelope
                                  : envelope.contains(reference);
  const bool sound = actual.contains(reference);
  const bool precise = envelope.contains(actual);
  const bool ok = result.space_dimension() == dim && result.OK()
    && reference_ok && sound && precise;
  nout << "bounded image oracle: (" << lower << ")/" << denominator
       << " <= " << var << "' <= (" << upper << ")/"
       << denominator << "\n";
  if (!ok) {
    nout << "reference_ok = " << reference_ok << ", sound = " << sound
         << ", precise = " << precise << "\n";
    print_constraints(input, "*** input ***");
    print_constraints(reference, "*** exact relation image ***");
    print_constraints(result, "*** computed image ***");
    print_constraints(envelope, "*** expected precision envelope ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001117
*/
bool
self_referential_upper_bound_uses_old_target() {
  const Variable v(0), w(1), z(2);
  const std::array<int, 2> denominators = {{1, -2}};
  for (const int d : denominators) {
    TBD_Shape self(3);
    self.add_constraint(v >= 0);
    self.add_constraint(v <= 2);
    self.add_constraint(w >= 3);
    self.add_constraint(w <= 5);
    self.add_constraint(z - w == 1);
    C_Polyhedron self_expected(3);
    self_expected.add_constraint(v >= -2);
    self_expected.add_constraint(v <= 2);
    self_expected.add_constraint(w >= 3);
    self_expected.add_constraint(w <= 5);
    self_expected.add_constraint(z - w == 1);
    // The upper bound refers to old v, which needs a temporary dimension.
    // The union of [-v, -v+2] for old v in [0,2] is exactly [-2,2].
    if (!check_bounded_image(self, v, -d*v, d*(-v + 2), d,
                             self_expected, true)) {
      return false;
    }
    for (const bool lower_bounded : {false, true}) {
      TBD_Shape other(3);
      other.add_constraint(v - w == 4);
      other.add_constraint(w <= 2);
      other.add_constraint(z - w == 1);
      C_Polyhedron envelope(3);
      envelope.add_constraint(w <= 2);
      envelope.add_constraint(z - w == 1);
      envelope.add_constraint(v >= -4);
      if (lower_bounded) {
        other.add_constraint(w >= 0);
        envelope.add_constraint(w >= 0);
        envelope.add_constraint(v <= 2);
      }
      // v' + w <= 2 is not a difference constraint.  A finite lower
      // bound on w permits v' <= 2; otherwise no unary upper bound exists.
      if (!check_bounded_image(other, v, Linear_Expression(-4*d),
                               d*(-w + 2), d, envelope, false)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001117
*/
bool
single_free_contributor_preserves_only_representable_slopes() {
  const Variable v(0), w(1), z(2);
  struct Case {
    int coefficient;
    bool old_target;
  };
  const std::array<Case, 4> cases
    = {{{1, false}, {1, true}, {-1, false}, {2, false}}};
  for (const Case& c : cases) {
    TBD_Shape input(3);
    input.add_constraint(z >= 0);
    input.add_constraint(z <= 2);
    C_Polyhedron envelope(3);
    envelope.add_constraint(z >= 0);
    envelope.add_constraint(z <= 2);
    if (!c.old_target && c.coefficient == 1) {
      // The only free contributor is w with coefficient +1.  Although
      // v'-w depends on z, its extrema -1 and 5 are difference bounds.
      envelope.add_constraint(v - w >= -1);
      envelope.add_constraint(v - w <= 5);
    }
    // Other slopes have no finite v'-w bound.  When the free contributor
    // is old v, projection removes it and leaves exactly the z bounds.
    const Variable contributor = c.old_target ? v : w;
    const Linear_Expression middle = c.coefficient*contributor + 2*z;
    for (const int d : {1, -2}) {
      if (!check_bounded_image(input, v, d*(middle - 1),
                               d*(middle + 1), d, envelope, c.old_target)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001117
*/
bool
multiple_free_contributors_preserve_finite_lower_bound() {
  const Variable v(0), w(1), y(2), z(3);
  TBD_Shape input(4);
  input.add_constraint(z >= 0);
  input.add_constraint(z <= 2);
  C_Polyhedron envelope(4);
  envelope.add_constraint(z >= 0);
  envelope.add_constraint(z <= 2);
  envelope.add_constraint(v >= -4);
  // Two free contributors prevent a unary or difference upper bound.
  // The representable lower bound and the untouched bounds must survive.
  if (!check_bounded_image(input, v, Linear_Expression(-4),
                           w - y - 2*z + 1, 1, envelope, false)) {
    return false;
  }
  const TBD_Shape empty(4, EMPTY);
  const C_Polyhedron empty_expected(4, EMPTY);
  return check_bounded_image(empty, v, -v, -v + 2, 1,
                             empty_expected, true);
}

/*! @verifies PPL-SPEC-001117 */
bool
bounded_integer_interval_image_retains_representable_bounds() {
  const Variable A(0);
  const Variable B(1);
  BD_Shape<int8_t> bds(2);
  bds.add_constraint(B == 112);
  // Both numerators exceed the range even though the two endpoints fit.
  bds.bounded_affine_image(A, 3*B - 124, 3*B - 120, 2);
  BD_Shape<int8_t> expected(2);
  expected.add_constraint(B == 112);
  expected.add_constraint(A >= 106);
  expected.add_constraint(A <= 108);
  return bds.OK() && bds == expected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(equal_bounds_copy_axis);
  DO_TEST(equal_bounds_translate_self);
  DO_TEST(equal_constant_bounds_fix_target);
  DO_TEST(equal_identity_bounds_preserve_shape);
  DO_TEST(scaled_equal_bounds_translate_self);
  DO_TEST(scaled_equal_bounds_copy_axis);
  DO_TEST(equal_negative_self_bounds_preserve_difference_interval);
  DO_TEST(constant_lower_bound_survives_unbounded_upper_expression);
  DO_TEST(self_upper_expression_retains_finite_bound);
  DO_TEST(negative_self_lower_expression_retains_finite_bound);
  DO_TEST(fractional_negative_self_lower_bound_is_preserved);
  DO_TEST(negative_denominator_unbounded_expressions_forget_target);
  DO_TEST(reject_upper_expression_outside_space);
  DO_TEST(reject_lower_expression_outside_space);
  DO_TEST(reject_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(self_referential_upper_bound_uses_old_target);
  DO_TEST(single_free_contributor_preserves_only_representable_slopes);
  DO_TEST(multiple_free_contributors_preserve_finite_lower_bound);
  DO_TEST(bounded_integer_interval_image_retains_representable_bounds);
END_MAIN
