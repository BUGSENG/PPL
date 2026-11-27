/* Test BD_Shape::affine_preimage().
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

namespace {

/*! @verifies PPL-SPEC-001112 */
bool
copy_preimage_projects_old_target_axis() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(x, y);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(x, y) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
offset_copy_preimage_detects_difference_contradiction() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B - 3 >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, B-1);

  // A' = B - 1 cannot satisfy A' - B >= 3.
  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, B-1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
self_translation_preimage_shifts_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 2);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, 2*A + 2, 2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, 2*A + 2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
constant_preimage_forgets_valid_target_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 2);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(B, Linear_Expression(3));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(B, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
reject_preimage_with_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::affine_preimage(v, expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    bds.affine_preimage(x, x + 1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001112 */
bool
reject_preimage_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::affine_preimage(v, expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BDS.
    bds.affine_preimage(y, z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001112 */
bool
negative_denominator_preimage_retains_unaffected_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, 4*B + 6*C + 2, -2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, 4*B + 6*C + 2, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
positive_self_preimage_tightens_unary_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, 2*A + 3*C + 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -2);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, 2*A + 3*C + 2, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
positive_self_preimage_preserves_independent_halfspaces() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, 2*A + 3*C + 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -2);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, -3*A + C - 1, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
sign_reversing_self_preimage_forgets_unrepresentable_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, 3*A + C - 1, -2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, 3*A + C - 1, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
positive_ratio_self_preimage_retains_independent_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(A, -3*A + C - 1, -2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(A, -3*A + C - 1, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
multi_axis_preimage_uses_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(4);
  bds.add_constraint(A == 2);
  bds.add_constraint(B == 0);
  bds.add_constraint(C >= -3);
  bds.add_constraint(D <= 5);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(D, 4*A - B + 2*C + 5*D - 1, 3);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A == 2);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C >= -3);
  known_result.add_constraint(5*D <= 14);

  bool ok = check_result(bds, known_result, "7.63e-7", "3.82e-7", "1.91e-7");

  print_constraints(bds, "*** bds.affine_preimage"
                        "(D, 4*A - B + 2*C + 5*D - 1, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
negation_preimage_reverses_halfspace() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  bds.affine_preimage(B, -B);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(B, -B) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
double_negation_preimage_is_identity() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.affine_preimage(B, -B, -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(B, -B, -1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001112 */
bool
negative_offset_preimage_transfers_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= -1);
  bds.add_constraint(B <= 0);
  bds.add_constraint(C >= 0);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C >= 0);

  bds.affine_preimage(B, -3*B + 6, 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.affine_preimage(B, -3*B + 6, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001111
*/
bool
fractional_image_preserves_negative_upper_bound() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A <= -1);

  print_constraints(bds, "*** bds ***");

  bds.affine_image(A, 2*A, 3);

  BD_Shape<mpq_class> mpq_known_result(1);
  mpq_known_result.add_constraint(3*A <= -2);

  bool ok = check_result(bds, mpq_known_result,
                         "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(bds, "*** bds.affine_image(A, 2*A, 3) ***");

  return ok;
}

// Relate distinct post-state and pre-state coordinates, then eliminate
// the post-state.  Neither the oracle nor the hand-derived expectations
// uses an affine image or preimage operation.
/*! @verifies PPL-SPEC-001112 */
bool
check_unit_preimage(const TBD_Shape& post, Variable var, Variable source,
                    int constant, int denominator,
                    const Rational_Reference::Polyhedron& expected,
                    const Rational_Reference::Polyhedron& envelope) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  // Preserve the input's closure/reduction state: conversion to a
  // polyhedron may close its argument, so convert a separate copy.
  TBD_Shape actual(post);
  const TBD_Shape oracle_input(post);
  const dimension_type dim = post.space_dimension();
  Rational_Reference::Polyhedron reference(oracle_input);
  reference.add_space_dimensions_and_embed(PPL_Test::checked_integer_cast<unsigned>(dim));
  Variables_Set post_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable after(i), before(dim + i);
    post_variables.insert(after);
    if (i != var.id()) {
      reference.add_constraint(after == before);
    }
  }
  reference.add_constraint(denominator*var
                           == denominator*Variable(dim + source.id())
                              + constant);
  reference.remove_space_dimensions(post_variables);

  actual.affine_preimage(var, denominator*source + constant, denominator);
  const bool state_ok = actual.space_dimension() == dim && actual.OK();
  const Constraint_System before_reduction(actual.constraints());
  const Rational_Reference::Polyhedron result(actual);
  Rational_Reference::Polyhedron reduced(PPL_Test::checked_integer_cast<unsigned>(dim));
  reduced.add_constraints(actual.minimized_constraints());
  const bool reference_ok = reference == expected;
  const bool sound = result.contains(reference);
  const bool precise = envelope.contains(result);
  // With inexact coefficients, reduction can discard a bound whose
  // implication relies on rounded arithmetic.  Its exported polyhedron
  // can then be slightly larger; still require soundness and the same
  // precision envelope.  Exact coefficients must preserve the full set.
  const bool reduction_ok = has_exact_coefficient_type(actual)
    ? reduced == result
    : reduced.contains(result) && envelope.contains(reduced);
  const bool final_ok = actual.OK();
  const bool ok = state_ok && reference_ok && sound && precise
    && reduction_ok && final_ok;
  nout << "unit preimage oracle: " << var << "' = " << source
       << " + (" << constant << ")/(" << denominator << ")\n";
  if (!ok) {
    nout << "reference_ok = " << reference_ok << ", sound = " << sound
         << ", precise = " << precise << ", state_ok = " << state_ok
         << ", reduction_ok = " << reduction_ok << ", final_ok = " << final_ok
         << "\n";
    nout << "*** raw result constraints ***\n" << before_reduction
         << "\n";
    print_constraints(post, "*** post-state ***");
    print_constraints(reference, "*** projected preimage ***");
    print_constraints(expected, "*** hand-derived preimage ***");
    print_constraints(result, "*** computed preimage ***");
    print_constraints(reduced, "*** reduced preimage ***");
    print_constraints(envelope, "*** precision envelope ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
unit_copy_preimage_transfers_both_relational_orientations() {
  const Variable C(2), D(3);
  for (const dimension_type target : {0, 1}) {
    const Variable A(target), B(1 - target);
    TBD_Shape post(4);
    post.add_constraint(A >= 1);
    post.add_constraint(A <= 5);
    post.add_constraint(B >= -10);
    post.add_constraint(B <= 10);
    post.add_constraint(A - C >= -2);
    post.add_constraint(A - C <= 3);
    post.add_constraint(C - D == 1);
    for (const int denominator : {1, -3, 2}) {
      const int offset = denominator == 2 ? 0 : 2;
      Rational_Reference::Polyhedron expected(4);
      expected.add_constraint(B >= 1 - offset);
      expected.add_constraint(B <= 5 - offset);
      expected.add_constraint(B - C >= -2 - offset);
      expected.add_constraint(B - C <= 3 - offset);
      expected.add_constraint(C - D == 1);
      // A' = B + offset transfers both orientations of unary and
      // relational bounds to B, retaining C-D and leaving old A free.
      // Include the zero-offset path, which needs no rounded arithmetic.
      if (!check_unit_preimage(post, A, B, offset*denominator, denominator,
                               expected, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
unit_copy_preimage_checks_exact_substitution_consistency() {
  const Variable A(0), B(1), C(2);
  for (int test_case = 0; test_case != 8; ++test_case) {
    TBD_Shape post(3);
    post.add_constraint(C >= 0);
    post.add_constraint(C <= 1);
    switch (test_case) {
    case 0:
      // Substitution contradicts an upper bound on A'-B.
      post.add_constraint(A - B <= 1);
      break;
    case 1:
      // Substitution contradicts the opposite matrix orientation.
      post.add_constraint(B - A <= -3);
      break;
    case 2:
      // Closure must expose the inconsistent A'-B <= 1 bound.
      post.add_constraint(A - C <= 1);
      post.add_constraint(C - B <= 0);
      break;
    case 3:
      // A tight, consistent A'-B bound becomes a tautology.
      post.add_constraint(A - B == 2);
      break;
    case 4:
      // A' = B + 3/2 cannot satisfy 0 <= A'-B <= 1.  Check
      // consistency before rounding the offset for integer coefficients.
      post.add_constraint(A - B >= 0);
      post.add_constraint(A - B <= 1);
      break;
    case 5:
      post.add_constraint(B - A <= 0);
      break;
    case 6:
      // The zero-offset path must also test both orientations.
      post.add_constraint(A - B <= -1);
      break;
    default:
      post.add_constraint(B - A <= -1);
      break;
    }
    Rational_Reference::Polyhedron expected(3, test_case == 3 ? UNIVERSE : EMPTY);
    if (test_case == 3) {
      expected.add_constraint(C >= 0);
      expected.add_constraint(C <= 1);
    }
    const int denominator = test_case >= 4 || test_case % 2 != 0 ? -2 : 1;
    const int constant = test_case >= 6 ? 0
      : (test_case == 4 ? -3 : (test_case == 5 ? 1 : 2*denominator));
    if (!check_unit_preimage(post, A, B, constant, denominator,
                             expected, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
fractional_unit_copy_preimage_rounds_outward() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape post(4);
  post.add_constraint(A >= 1);
  post.add_constraint(A <= 4);
  post.add_constraint(B >= -4);
  post.add_constraint(B <= 5);
  post.add_constraint(A - C >= -1);
  post.add_constraint(A - C <= 2);
  post.add_constraint(C - D == 2);
  // The compact profile uses dyadic quarters so exported bounds also fit.
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const int positive_denominator = 4;
#else
  const int positive_denominator = 3;
#endif
  for (const int denominator : {positive_denominator, -2}) {
    Rational_Reference::Polyhedron expected(4);
    expected.add_constraint(C - D == 2);
    if (denominator > 0) {
      // A' = B + 1/3.
      expected.add_constraint(denominator*B >= denominator - 1);
      expected.add_constraint(denominator*B <= 4*denominator - 1);
      expected.add_constraint(denominator*(B - C) >= -denominator - 1);
      expected.add_constraint(denominator*(B - C) <= 2*denominator - 1);
    }
    else {
      // A' = B - 1/2.
      expected.add_constraint(2*B >= 3);
      expected.add_constraint(2*B <= 9);
      expected.add_constraint(2*(B - C) >= -1);
      expected.add_constraint(2*(B - C) <= 5);
    }
    Rational_Reference::Polyhedron envelope(expected);
    if (std::numeric_limits<TBD_Shape::coefficient_type>::is_integer) {
      // Integer coefficient types round each fractional difference bound
      // outwards.  The tight rounded bounds are all small integers.
      envelope = Rational_Reference::Polyhedron(4);
      envelope.add_constraint(C - D == 2);
      envelope.add_constraint(B >= (denominator > 0 ? 0 : 1));
      envelope.add_constraint(B <= (denominator > 0 ? 4 : 5));
      envelope.add_constraint(B - C >= (denominator > 0 ? -2 : -1));
      envelope.add_constraint(B - C <= (denominator > 0 ? 2 : 3));
    }
    else if (denominator == 3 && !has_exact_coefficient_type(post)) {
      // Binary floating point cannot represent thirds.  Allow a small
      // rational error while still requiring sound outward rounding.
      envelope = Rational_Reference::Polyhedron(4);
      envelope.add_constraint(C - D == 2);
      envelope.add_constraint(3072*B >= 2047);
      envelope.add_constraint(3072*B <= 11265);
      envelope.add_constraint(3072*(B - C) >= -4097);
      envelope.add_constraint(3072*(B - C) <= 5121);
    }
    if (!check_unit_preimage(post, A, B, 1, denominator,
                             expected, envelope)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
unit_copy_preimage_preserves_cache_and_degenerate_states() {
  const Variable A(0), B(1), C(2);
  for (const Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    const TBD_Shape post(3, kind);
    const Rational_Reference::Polyhedron expected(3, kind);
    if (!check_unit_preimage(post, A, B, 2, 1, expected, expected)) {
      return false;
    }
  }
  // Overflow in the rounded translation of an unconstrained target
  // must neither restrict the source nor lose untouched relationships.
  TBD_Shape unbounded_target(3);
  unbounded_target.add_constraint(B - C == 1);
  Rational_Reference::Polyhedron unbounded_expected(3);
  unbounded_expected.add_constraint(B - C == 1);
  if (!check_unit_preimage(unbounded_target, A, B,
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
                           127,
#else
                           512,
#endif
                           1,
                           unbounded_expected, unbounded_expected)) {
    return false;
  }
  for (int state = 0; state != 3; ++state) {
    TBD_Shape post(3);
    post.add_constraint(A >= 1);
    post.add_constraint(A <= 3);
    post.add_constraint(B - C == 1);
    if (state == 1) {
      // Force shortest-path closure before the operation.
      if (post.is_empty()) {
        return false;
      }
    }
    else if (state == 2) {
      // Exercise cached shortest-path reduction as well as closure.
      post.minimized_constraints();
    }
    Rational_Reference::Polyhedron expected(3);
    expected.add_constraint(B >= 0);
    expected.add_constraint(B <= 2);
    expected.add_constraint(B - C == 1);
    if (!check_unit_preimage(post, A, B, 1, 1, expected, expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
unit_copy_preimage_recomputes_rounded_closure() {
  // A narrow global Coefficient cannot express the mantissa-boundary
  // offset, even when the shape has wide bounds.
#if PPL_COEFFICIENT_BITS != 0 && PPL_COEFFICIENT_BITS < 32
  const int offset = 8;
#else
  const int offset = 16777216;
#endif
  if (offset > 8 && std::numeric_limits<TBD_Shape::coefficient_type>::is_bounded
      && std::numeric_limits<TBD_Shape::coefficient_type>::digits < 24) {
    return true;
  }
  const Variable A(0), B(1), C(2);
  TBD_Shape post(3);
  post.add_constraint(C <= offset);
  post.add_constraint(A - C <= 1);
  Rational_Reference::Polyhedron expected(3);
  expected.add_constraint(C <= offset);
  expected.add_constraint(B - C <= 1 - offset);
  // Float closure rounds the implied A <= 2^24+1 bound to 2^24+2.
  // Translating that row alone gives B <= 2, whereas the transferred
  // relational bound and C <= 2^24 imply B <= 1.  Re-establish closure
  // rather than assuming that translation preserves the cached state.
  return check_unit_preimage(post, A, B, offset, 1, expected, expected);
}

/*! @verifies PPL-SPEC-001112 */
bool
translated_copy_preserves_stronger_lower_bound() {
  for (const dimension_type target : {0, 1}) {
    const Variable A(target), B(1 - target);
    BD_Shape<mpq_class> post(2);
    post.add_constraint(A >= 0);
    post.add_constraint(A <= 3);
    post.add_constraint(B >= 0);
    post.add_constraint(B <= 1);

    // Substituting A' = B + 2 gives -2 <= B <= 1.  The old B
    // lower bound is stronger, and its upper bound ties the transferred
    // upper bound.  Old A is free, so the exact preimage is this cylinder.
    Generator_System cylinder_generators;
    cylinder_generators.insert(point());
    cylinder_generators.insert(point(B));
    cylinder_generators.insert(line(A));
    const C_Polyhedron cylinder(cylinder_generators);

    Generator_System segment_generators;
    segment_generators.insert(point(-3*A));
    segment_generators.insert(point(-3*A + B));
    const C_Polyhedron segment(segment_generators);

    for (const int denominator : {1, 2}) {
      BD_Shape<mpq_class> actual(post);
      actual.affine_preimage(A, denominator*B + 2*denominator, denominator);
      const C_Polyhedron before_refinement(actual);
      const BD_Shape<mpq_class> saved(actual);
      actual.refine_with_constraint(A == -3);
      const C_Polyhedron after_refinement(actual);
      const C_Polyhedron saved_result(saved);
      const bool ok = before_refinement == cylinder
        && after_refinement == segment && saved_result == cylinder
        && actual.OK() && saved.OK();
      if (!ok) {
        nout << "translated-copy target = " << target
             << ", denominator = " << denominator << "\n";
        print_constraints(before_refinement, "*** preimage ***");
        print_constraints(cylinder, "*** expected cylinder ***");
        print_constraints(after_refinement, "*** refined copy ***");
        print_constraints(segment, "*** expected segment ***");
        print_constraints(saved_result, "*** saved preimage ***");
        return false;
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001112 */
bool
unit_preimage_literal_interval_history(int alo, int ahi, int blo, int bhi,
                                       bool relative) {
  const Variable A(0), B(1), C(2);
  for (bool reverse : {false, true})
    for (bool warm : {false, true})
      for (int denominator : {1, 2, -1, -2}) {
        const Variable target(reverse ? B : A), donor(reverse ? A : B);
        BD_Shape<mpq_class> shape(relative ? 3 : 2);
        const Linear_Expression a = relative ? Linear_Expression(target - C)
                                             : Linear_Expression(target);
        const Linear_Expression b =
          relative ? Linear_Expression(donor - C) : Linear_Expression(donor);
        shape.add_constraint(a >= alo);
        shape.add_constraint(a <= ahi);
        shape.add_constraint(b >= blo);
        shape.add_constraint(b <= bhi);
        if (relative) {
          shape.add_constraint(C >= -2);
          shape.add_constraint(C <= 2);
        }
        if (warm)
          (void) shape.minimized_constraints();
        shape.affine_preimage(target, denominator * donor, denominator);
        C_Polyhedron expected(relative ? 3 : 2);
        const int low = alo > blo ? alo : blo, high = ahi < bhi ? ahi : bhi;
        expected.add_constraint(b >= low);
        expected.add_constraint(b <= high);
        if (relative) {
          expected.add_constraint(C >= -2);
          expected.add_constraint(C <= 2);
        }
        if (!shape.OK() || C_Polyhedron(shape) != expected)
          return false;
        // Reapplying the same substitution is idempotent after target is
        // free.
        shape.affine_preimage(target, donor);
        if (!shape.OK() || C_Polyhedron(shape) != expected)
          return false;
      }
  return true;
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
copy_preimage_retains_stronger_donor_lower_bound() {
  return unit_preimage_literal_interval_history(-5, 3, -1, 5, false);
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
copy_preimage_retains_stronger_donor_upper_bound() {
  return unit_preimage_literal_interval_history(-1, 5, -5, 3, false);
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
copy_preimage_equal_intervals_preserve_closed_cache() {
  return unit_preimage_literal_interval_history(-2, 4, -2, 4, false);
}

/*!
  @verifies PPL-SPEC-001112
*/
bool
copy_preimage_transfers_relative_lower_and_upper_bounds() {
  return unit_preimage_literal_interval_history(-5, 3, -1, 5, true) &&
         unit_preimage_literal_interval_history(-1, 5, -5, 3, true);
}

/*! @verifies PPL-SPEC-001112 */
bool
bounded_integer_preimage_keeps_finite_inverse_bounds() {
  const Variable A(0);
  BD_Shape<int8_t> bds(1);
  bds.add_constraint(A == 112);
  // The inverse evaluates (4*A - 112)/3, whose numerator does not fit.
  const BD_Shape<int8_t> expected(bds);
  bds.affine_preimage(A, 3*A + 112, 4);
  return bds.OK() && bds == expected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_preimage_projects_old_target_axis);
  DO_TEST(offset_copy_preimage_detects_difference_contradiction);
  DO_TEST(self_translation_preimage_shifts_lower_bound);
  DO_TEST(constant_preimage_forgets_valid_target_bound);
  DO_TEST(reject_preimage_with_zero_denominator);
  DO_TEST(reject_preimage_expression_outside_space);
  DO_TEST(negative_denominator_preimage_retains_unaffected_bounds);
  DO_TEST(positive_self_preimage_tightens_unary_bound);
  DO_TEST(positive_self_preimage_preserves_independent_halfspaces);
  DO_TEST(sign_reversing_self_preimage_forgets_unrepresentable_relation);
  DO_TEST(positive_ratio_self_preimage_retains_independent_bounds);
  DO_TEST(multi_axis_preimage_uses_fixed_coordinates);
  DO_TEST(negation_preimage_reverses_halfspace);
  DO_TEST(double_negation_preimage_is_identity);
  DO_TEST(negative_offset_preimage_transfers_lower_bound);
  DO_TEST(fractional_image_preserves_negative_upper_bound);
  DO_TEST(unit_copy_preimage_transfers_both_relational_orientations);
  DO_TEST(unit_copy_preimage_checks_exact_substitution_consistency);
  DO_TEST(fractional_unit_copy_preimage_rounds_outward);
  DO_TEST(unit_copy_preimage_preserves_cache_and_degenerate_states);
  DO_TEST(unit_copy_preimage_recomputes_rounded_closure);
  DO_TEST(translated_copy_preserves_stronger_lower_bound);
  DO_TEST(copy_preimage_retains_stronger_donor_lower_bound);
  DO_TEST(copy_preimage_retains_stronger_donor_upper_bound);
  DO_TEST(copy_preimage_equal_intervals_preserve_closed_cache);
  DO_TEST(copy_preimage_transfers_relative_lower_and_upper_bounds);
  DO_TEST(bounded_integer_preimage_keeps_finite_inverse_bounds);
END_MAIN
