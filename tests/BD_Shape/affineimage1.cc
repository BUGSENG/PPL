/* Test BD_Shape::affine_image().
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

#include "../checked_test_conversions.hh"
#include "ppl_test.hh"
#include "rationalreference.hh"
#include <algorithm>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*! @verifies PPL-SPEC-001111 */
bool
copy_axis_overwrites_previous_target_bounds() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, y);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, y) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
translate_axis_updates_unary_bounds() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, x + 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y <= 7);
  known_result.add_constraint(x <= 6);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, x + 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
assign_constant_fixes_target_axis() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, Linear_Expression(4));

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x == 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
identity_assignment_preserves_constraints() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.affine_image(x, x);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, x) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
scaled_self_translation_reduces_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(x - y <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, 2*x - 2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
scaled_copy_reduces_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(y, 2*x, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y - x == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(y, 2*x, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
scaled_offset_copy_reduces_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(y, 3*x + 3, 3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y - x == 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(y, 3*x + 3, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_denominator_combination_encloses_extrema() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(x >= 0);
  bds.add_constraint(y <= 2);
  bds.add_constraint(y >= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, -2*x - 3*y + 1, -5);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(5*x >= -4);
  known_result.add_constraint(5*x <= 7);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y >= -1);
  known_result.add_constraint(y - x <= 1);
  known_result.add_constraint(5*x - 5*y <= 3);

  bool ok = check_result(bds, known_result, "3.70e-7", "2.10e-7", "1.44e-7");

  print_constraints(bds, "*** bds.affine_image(x, -2*x - 3*y + 1, -5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
mixed_sign_three_axis_image_keeps_finite_upper_bound() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);
  bds.add_constraint(z >= 3);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(z, x + 2*y -3*z + 2, 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(2*z <= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(z, x + 2*y -3*z + 2, 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
negative_denominator_image_keeps_one_sided_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(4);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 2);
  bds.add_constraint(B >= 1);
  bds.add_constraint(C <= 0);
  bds.add_constraint(D == 3);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(A, -B + 2*C + 1, -3);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C <= 0);
  known_result.add_constraint(D == 3);
  known_result.add_constraint(3*B - 3*A <= 5);

  bool ok = check_result(bds, known_result, "7.95e-8", "7.95e-8", "7.95e-8");

  print_constraints(bds, "*** bds.affine_image(A, -B + 2*C + 1, -3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
unbounded_expression_operand_frees_target() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(x, 2*y + z + 2, 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_image(x, 2*y + z + 2, 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001111 */
bool
reject_translation_with_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x - y >= 0);
  bds.add_constraint(x >= 0);
  bds.add_constraint(x <= 2);

  Linear_Expression coeff1 = x + 1;

  try {
    // This is an incorrect use of method
    // BD_Shape::affine_image(v, expr, d): it is illegal to apply
    // the method to a linear expression with the denominator equal to
    // zero.
    Coefficient d = 0;
    bds.affine_image(x, coeff1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001111 */
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(1);
  bds.add_constraint(x >= 1);

  try {
    // This is an invalid used of the method
    // BD_Shape::affine_image(v, expr, d): it is illegal to
    // apply this method to a variable that is not in the space of
    // the polyhedron.
    bds.affine_image(y, x + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001111 */
bool
reject_expression_axis_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= 1);
  bds.add_constraint(y >= 1);

  try {
    // This is an invalid used of the method
    // BD_Shape::affine_image(v, expr, d): it is illegal to
    // use a variable in the expression that does not appear in the
    // space of the polyhedron.
    bds.affine_image(y, x + z + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001111 */
bool
reject_scaled_image_with_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x - y >= 0);
  bds.add_constraint(x >= 0);
  bds.add_constraint(x <= 2);

  Linear_Expression coeff1 = 2*x + 1;

  try {
    // This is an incorrect use of method
    // BD_Shape::affine_image(v, expr, d): it is illegal to apply
    // the method to a linear expression with the denominator equal to
    // zero.
    Coefficient d = 0;
    bds.affine_image(x, coeff1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Compute a translation by relating separate old and new coordinates and
// projecting out the old state.  No affine transformer is used by the oracle.
/*! @verifies PPL-SPEC-001111 */
bool
check_translation(const TBD_Shape& input, Variable var,
                  Coefficient_traits::const_reference numerator,
                  Coefficient_traits::const_reference denominator,
                  const Rational_Reference::Polyhedron& expected,
                  const Rational_Reference::Polyhedron& envelope,
                  bool preimage = false) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  TBD_Shape actual(input);
  const TBD_Shape oracle_input(input);
  const dimension_type dim = input.space_dimension();
  Rational_Reference::Polyhedron reference(oracle_input);
  reference.add_space_dimensions_and_embed(PPL_Test::checked_integer_cast<unsigned>(dim));
  Variables_Set old_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable before(i), after(dim + i);
    old_variables.insert(before);
    if (i != var.id()) {
      reference.add_constraint(after == before);
    }
  }
  Coefficient relation_constant(numerator);
  if (preimage) {
    relation_constant = -relation_constant;
  }
  reference.add_constraint(denominator*Variable(dim + var.id())
                           == denominator*var + relation_constant);
  reference.remove_space_dimensions(old_variables);

  if (preimage) {
    actual.affine_preimage(var, denominator*var + numerator, denominator);
  }
  else {
    actual.affine_image(var, denominator*var + numerator, denominator);
  }
  const bool state_ok = actual.space_dimension() == dim && actual.OK();
  const Rational_Reference::Polyhedron result(actual);
  const Rational_Reference::Polyhedron reduced(actual.minimized_constraints());
  const bool reference_ok = reference == expected;
  const bool sound = result.contains(reference);
  const bool precise = envelope.contains(result);
  const bool reduction_ok = reduced == result;
  const bool ok = state_ok && reference_ok && sound && precise
    && reduction_ok && actual.OK();
  nout << (preimage ? "translation preimage oracle: "
                    : "translation image oracle: ")
       << var << " += (" << numerator
       << ")/(" << denominator << ")\n";
  if (!ok) {
    nout << "state_ok = " << state_ok << ", reference_ok = " << reference_ok
         << ", sound = " << sound << ", precise = " << precise
         << ", reduction_ok = " << reduction_ok << "\n";
    print_constraints(reference, "*** projected image ***");
    print_constraints(result, "*** computed image ***");
    print_constraints(expected, "*** hand-derived image ***");
    print_constraints(envelope, "*** precision envelope ***");
    print_constraints(reduced, "*** reduced image ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
*/
bool
translation_recomputes_rounded_difference_closure() {
  const bool bounded_integer
    = std::numeric_limits<TBD_Shape::coefficient_type>::is_integer
      && std::numeric_limits<TBD_Shape::coefficient_type>::is_bounded;
  if (bounded_integer
      && std::numeric_limits<TBD_Shape::coefficient_type>::digits < 24) {
    return true;
  }
  const Variable A(0), C(1);
  Coefficient k = 1;
  // Exact arithmetic uses the float boundary as an integral control.
  const int exponent
    = std::numeric_limits<TBD_Shape::coefficient_type>::is_exact
      ? 24 : std::numeric_limits<TBD_Shape::coefficient_type>::digits;
  mul_2exp_assign(k, k,
                  fixture_exponent(exponent));
  for (const int sign : {1, -1}) {
    for (const int denominator : {1, -2}) {
      TBD_Shape input(2);
      input.add_constraint(sign*C <= k);
      input.add_constraint(sign*(A - C) <= 1);
      if (denominator == 1) {
        if (input.is_empty()) {
          return false;
        }
      }
      else {
        input.minimized_constraints();
      }
      Rational_Reference::Polyhedron expected(2);
      expected.add_constraint(sign*C <= k);
      expected.add_constraint(sign*(A - C) <= 1 - k);
      // For float k=2^24, for double k=2^53.  Initial closure rounds
      // sign*A <= k+1 to k+2.  Translating that unary bound gives 2,
      // but the exact translated relational bound implies sign*A <= 1.
      if (!check_translation(input, A, -sign*denominator*k, denominator,
                             expected, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
*/
bool
translation_preserves_finite_bounds_across_integer_overflow() {
  if (!(std::numeric_limits<TBD_Shape::coefficient_type>::is_integer
        && std::numeric_limits<TBD_Shape::coefficient_type>::is_bounded)) {
    return true;
  }
  const Variable A(0), C(1);
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                  fixture_exponent(std::numeric_limits<TBD_Shape::coefficient_type>::digits - 1));
  for (const int sign : {1, -1}) {
    TBD_Shape input(2);
    input.add_constraint(sign*C <= -k);
    input.add_constraint(sign*(A - C) <= k);
    input.minimized_constraints();
    Rational_Reference::Polyhedron expected(2);
    expected.add_constraint(sign*C <= -k);
    expected.add_constraint(sign*(A - C) <= 2*k);
    Rational_Reference::Polyhedron envelope(2);
    envelope.add_constraint(sign*C <= -k);
    envelope.add_constraint(sign*A <= k);
    // The translated difference bound 2*k overflows.  The finite unary
    // bound sign*A <= k must survive recomputation of redundant entries.
    const int denominator = sign == 1 ? 1 : -2;
    if (!check_translation(input, A, sign*denominator*k, denominator,
                           expected, envelope)) {
      return false;
    }
    TBD_Shape initially_overflowed(2);
    initially_overflowed.add_constraint(sign*C <= k);
    initially_overflowed.add_constraint(sign*(A - C) <= k);
    if (initially_overflowed.is_empty()) {
      return false;
    }
    expected = Rational_Reference::Polyhedron(2);
    expected.add_constraint(sign*C <= k);
    expected.add_constraint(sign*(A - C) <= 0);
    // Initial closure loses sign*A <= 2*k to overflow.  Translation
    // makes sign*A <= k representable, so closure must be recomputed.
    if (!check_translation(initially_overflowed, A, -sign*denominator*k,
                           denominator, expected, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001111
  @verifies PPL-SPEC-001112
*/
bool
fractional_translation_invalidates_old_reduction_safely() {
  const Variable A(0), C(1);
  for (const int denominator : {2, -2}) {
    TBD_Shape input(2);
    input.add_constraint(A == 0);
    input.add_constraint(C == 1);
    input.minimized_constraints();
    Rational_Reference::Polyhedron expected(2);
    expected.add_constraint(denominator*A == 1);
    expected.add_constraint(C == 1);
    Rational_Reference::Polyhedron envelope(expected);
    if (std::numeric_limits<TBD_Shape::coefficient_type>::is_integer) {
      envelope = Rational_Reference::Polyhedron(2);
      envelope.add_constraint(C == 1);
      envelope.add_constraint(A >= (denominator > 0 ? 0 : -1));
      envelope.add_constraint(A <= (denominator > 0 ? 1 : 0));
    }
    // Rounding a half-unit offset for an integer coefficient type
    // destroys zero-weight cycles and can invalidate the old reduction.
    // The untouched coordinate C must remain fixed at 1.
    if (!check_translation(input, A, 1, denominator, expected, envelope)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001111 */
bool
translation_handles_degenerate_identity_and_preimage_paths() {
  const Variable A(0), C(1);
  for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const TBD_Shape input(2, kind);
    const Rational_Reference::Polyhedron expected(2, kind);
    if (!check_translation(input, A, 1, -1, expected, expected)) {
      return false;
    }
  }
  TBD_Shape input(2);
  input.add_constraint(A - C == 1);
  input.add_constraint(C >= 0);
  input.add_constraint(C <= 2);
  input.minimized_constraints();
  Rational_Reference::Polyhedron unchanged(2);
  unchanged.add_constraint(A - C == 1);
  unchanged.add_constraint(C >= 0);
  unchanged.add_constraint(C <= 2);
  // The identity preserves the already-reduced representation.
  if (!check_translation(input, A, 0, -2, unchanged, unchanged)) {
    return false;
  }
  for (const bool preimage : {false, true}) {
    Rational_Reference::Polyhedron expected(2);
    expected.add_constraint(A - C == (preimage ? -1 : 3));
    expected.add_constraint(C >= 0);
    expected.add_constraint(C <= 2);
    // Exact integral controls exercise the rational and mpz fast paths.
    // The preimage delegates to the inverse translation A := A-2.
    if (!check_translation(input, A, -6, -3, expected, expected, preimage)) {
      return false;
    }
  }

  // The self-preimage overload delegates to affine_image(), so it must
  // also repair rounded closure.  Small bounded integers use an exactly
  // representable control instead of skipping this delegation entirely.
  const bool bounded_integer
    = std::numeric_limits<TBD_Shape::coefficient_type>::is_integer
      && std::numeric_limits<TBD_Shape::coefficient_type>::is_bounded;
  const int exponent = bounded_integer
    ? 2 : (has_exact_coefficient_type(input)
           ? 24 : std::numeric_limits<TBD_Shape::coefficient_type>::digits);
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                  fixture_exponent(exponent));
  TBD_Shape rounded(2);
  rounded.add_constraint(C <= k);
  rounded.add_constraint(A - C <= 1);
  if (rounded.is_empty()) {
    return false;
  }
  Rational_Reference::Polyhedron expected(2);
  expected.add_constraint(C <= k);
  expected.add_constraint(A - C <= 1 - k);
  return check_translation(rounded, A, -2*k, -2, expected, expected, true);
}

// A free contributor with unit coefficient leaves a finite difference
// even though the new target has no unary bounds.
/*! @verifies PPL-SPEC-001111 */
bool
test_unit_free_contributor() {
  const Variable A(0), B(1), C(2);
  Rational_Reference::Polyhedron expected(3);
  expected.add_constraint(C >= -2);
  expected.add_constraint(C <= 3);
  expected.add_constraint(A - B >= -3);
  expected.add_constraint(A - B <= 7);

  for (const int denominator : {2, -2}) {
    for (const bool reduced : {false, true}) {
      TBD_Shape input(3);
      input.add_constraint(A == 7);
      input.add_constraint(C >= -2);
      input.add_constraint(C <= 3);
      if (reduced) {
        input.minimized_constraints();
      }
      Rational_Reference::Polyhedron reference(input.constraints());
      const Linear_Expression expr = denominator*(B + 2*C + 1);
      reference.affine_image(A, expr, denominator);
      TBD_Shape result(input);
      result.affine_image(A, expr, denominator);
      const Rational_Reference::Polyhedron after(result.constraints());
      print_constraints(result, "*** unit free-contributor image ***");
      // A' - B = 2*C + 1 ranges exactly from -3 to 7.
      if (!input.OK() || !result.OK() || !reference.OK() || !after.OK()
          || !expected.OK() || after != expected
          || !after.contains(reference)
          || !reference.relation_with(point(-3*A - 2*C))
               .implies(Poly_Gen_Relation::subsumes())
          || !reference.relation_with(point(7*A + 3*C))
               .implies(Poly_Gen_Relation::subsumes())) {
        return false;
      }
    }
  }
  return true;
}

// Once two independent free contributors have exhausted both bound
// approximations, later positive and negative contributors stay free.
/*! @verifies PPL-SPEC-001111 */
bool
test_multiple_free_contributors() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  Rational_Reference::Polyhedron expected(5);
  expected.add_constraint(E == 3);

  for (const int denominator : {1, -2}) {
    for (const bool reduced : {false, true}) {
      TBD_Shape input(5);
      input.add_constraint(A == 7);
      input.add_constraint(E == 3);
      if (reduced) {
        input.minimized_constraints();
      }
      Rational_Reference::Polyhedron reference(input.constraints());
      const Linear_Expression expr = denominator*(B + 2*C - D + E);
      reference.affine_image(A, expr, denominator);
      TBD_Shape result(input);
      result.affine_image(A, expr, denominator);
      const Rational_Reference::Polyhedron after(result.constraints());
      print_constraints(result, "*** several free-contributor image ***");
      // A' = B + 2*C - D + 3 has no finite unary or difference bound.
      if (!input.OK() || !result.OK() || !reference.OK() || !after.OK()
          || !expected.OK() || after != expected
          || !after.contains(reference)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001111
*/
enum Reflected_Axis_Model {
  REFLECT_UPPER_HALFLINE,
  REFLECT_LOWER_HALFLINE,
  REFLECT_FREE_DONOR,
  REFLECT_BOUNDED_DONOR,
  REFLECT_SELF,
  REFLECT_SELF_TWICE,
  REFLECT_LINKED_FRAME,
  REFLECT_COPY_THEN_SELF
};

/*!
  @verifies PPL-SPEC-001111
*/
void
insert_reflected_endpoint(Constraint_System& rows, Variable v,
                          const mpq_class& value, bool lower) {
  Coefficient n, d;
  assign_r(n, value.get_num(), ROUND_NOT_NEEDED);
  assign_r(d, value.get_den(), ROUND_NOT_NEEDED);
  rows.insert(lower ? d*v >= n : d*v <= n);
}

// The exact image v'=-w+c has unary range c-range(w). A sum equality
// v'+w=c is outside the bounded-difference language; its best DB hull is
// exactly these unary bounds together with the untouched frame rows.
/*! @verifies PPL-SPEC-001111 */
bool
reflected_axis_history(Reflected_Axis_Model model) {
  for (unsigned axis : {0U, 2U}) {
    const Variable target(axis), donor(2 - axis), frame(1), fixed(3);
    for (int denominator : {1, -2, 3}) {
      for (int offset : {-3, 2}) {
        mpq_class c(offset, denominator);
        c.canonicalize();
        for (bool warm : {false, true}) {
          Constraint_System rows;
          rows.insert(target >= -2);
          rows.insert(target <= 3);
          rows.insert(fixed == 5);
          if (model == REFLECT_LINKED_FRAME) {
            rows.insert(donor - frame == 2);
          }
          else {
            rows.insert(frame >= -1);
            rows.insert(frame <= 4);
          }
          const bool self = model == REFLECT_SELF
            || model == REFLECT_SELF_TWICE;
          const bool finite_lower = model != REFLECT_UPPER_HALFLINE
            && model != REFLECT_FREE_DONOR;
          const bool finite_upper = model != REFLECT_LOWER_HALFLINE
            && model != REFLECT_FREE_DONOR;
          if (finite_lower) {
            rows.insert(donor >= -2);
          }
          if (finite_upper) {
            rows.insert(donor <= 3);
          }
          BD_Shape<mpq_class> actual(rows);
          if (warm) {
            actual.minimized_constraints();
          }
          const Rational_Reference::Polyhedron saved(actual.constraints());
          const Variable source = self ? target : donor;
          actual.affine_image(target,
                              -denominator*source + offset,
                              denominator);
          const bool twice = model == REFLECT_SELF_TWICE
            || model == REFLECT_COPY_THEN_SELF;
          if (twice) {
            actual.affine_image(target,
                                -denominator*target + offset,
                                denominator);
          }
          Constraint_System expected_rows;
          expected_rows.insert(fixed == 5);
          if (model == REFLECT_LINKED_FRAME) {
            expected_rows.insert(donor - frame == 2);
          }
          else {
            expected_rows.insert(frame >= -1);
            expected_rows.insert(frame <= 4);
          }
          if (finite_lower) {
            expected_rows.insert(donor >= -2);
          }
          if (finite_upper) {
            expected_rows.insert(donor <= 3);
          }
          if (self || finite_upper) {
            insert_reflected_endpoint(expected_rows, target,
                                       twice ? mpq_class(-2) : c - 3, true);
          }
          if (self || finite_lower) {
            insert_reflected_endpoint(expected_rows, target,
                                       twice ? mpq_class(3) : c + 2, false);
          }
          const Rational_Reference::Polyhedron expected(expected_rows);
          Rational_Reference::Polyhedron exact(saved);
          exact.affine_image(target,
                             -denominator*source + offset,
                             denominator);
          if (twice) {
            exact.affine_image(target,
                               -denominator*target + offset,
                               denominator);
          }
          const Rational_Reference::Polyhedron result(actual.constraints());
          if (!actual.OK() || result != expected || !result.contains(exact)) {
            nout << "reflected axis: model=" << model << " axis=" << axis
                 << " denominator=" << denominator << " offset=" << offset
                 << " warm=" << warm << '\n';
            print_constraints(result, "*** computed reflected DB hull ***");
            print_constraints(expected, "*** literal reflected DB hull ***");
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_upper_halfline_has_only_a_finite_target_lower_bound() {
  return reflected_axis_history(REFLECT_UPPER_HALFLINE);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_lower_halfline_has_only_a_finite_target_upper_bound() {
  return reflected_axis_history(REFLECT_LOWER_HALFLINE);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_free_donor_removes_every_old_target_bound() {
  return reflected_axis_history(REFLECT_FREE_DONOR);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_bounded_donor_has_the_literal_difference_hull() {
  return reflected_axis_history(REFLECT_BOUNDED_DONOR);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
self_reflection_reverses_signed_rational_endpoints() {
  return reflected_axis_history(REFLECT_SELF);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
two_self_reflections_restore_the_original_axis_interval() {
  return reflected_axis_history(REFLECT_SELF_TWICE);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_copy_preserves_the_donor_frame_equality() {
  return reflected_axis_history(REFLECT_LINKED_FRAME);
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
reflected_copy_then_self_reflection_restores_the_donor_range() {
  return reflected_axis_history(REFLECT_COPY_THEN_SELF);
}

/*! @verifies PPL-SPEC-001111 */
bool
bounded_integer_image_rounds_only_the_final_bound() {
  const Variable A(0);
  BD_Shape<int8_t> bds(1);
  bds.add_constraint(A == 112);
  // The numerator is -216; dividing makes the result fit again.
  bds.affine_image(A, 120 - 3*A, 2);
  BD_Shape<int8_t> expected(1);
  expected.add_constraint(A == -108);
  return bds.OK() && bds == expected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_axis_overwrites_previous_target_bounds);
  DO_TEST(translate_axis_updates_unary_bounds);
  DO_TEST(assign_constant_fixes_target_axis);
  DO_TEST(identity_assignment_preserves_constraints);
  DO_TEST(scaled_self_translation_reduces_denominator);
  DO_TEST(scaled_copy_reduces_denominator);
  DO_TEST(scaled_offset_copy_reduces_denominator);
  DO_TEST(negative_denominator_combination_encloses_extrema);
  DO_TEST(mixed_sign_three_axis_image_keeps_finite_upper_bound);
  DO_TEST(negative_denominator_image_keeps_one_sided_bound);
  DO_TEST(unbounded_expression_operand_frees_target);
  DO_TEST(reject_translation_with_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(reject_expression_axis_outside_space);
  DO_TEST(reject_scaled_image_with_zero_denominator);
  DO_TEST(translation_recomputes_rounded_difference_closure);
  DO_TEST(translation_preserves_finite_bounds_across_integer_overflow);
  DO_TEST(fractional_translation_invalidates_old_reduction_safely);
  DO_TEST(translation_handles_degenerate_identity_and_preimage_paths);
  DO_TEST(test_unit_free_contributor);
  DO_TEST(test_multiple_free_contributors);
  DO_TEST(reflected_upper_halfline_has_only_a_finite_target_lower_bound);
  DO_TEST(reflected_lower_halfline_has_only_a_finite_target_upper_bound);
  DO_TEST(reflected_free_donor_removes_every_old_target_bound);
  DO_TEST(reflected_bounded_donor_has_the_literal_difference_hull);
  DO_TEST(self_reflection_reverses_signed_rational_endpoints);
  DO_TEST(two_self_reflections_restore_the_original_axis_interval);
  DO_TEST(reflected_copy_preserves_the_donor_frame_equality);
  DO_TEST(reflected_copy_then_self_reflection_restores_the_donor_range);
  DO_TEST(bounded_integer_image_rounds_only_the_final_bound);
END_MAIN
