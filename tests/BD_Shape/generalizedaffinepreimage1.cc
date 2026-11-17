/* Test BD_Shape::generalized_affine_preimage().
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
#include <initializer_list>
#include <limits>

namespace {

/*! @verifies PPL-SPEC-001114 */
bool
compatible_constant_lower_update_forgets_target() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(2*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, GREATER_OR_EQUAL, Linear_Expression(-1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A == 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
incompatible_constant_upper_update_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(2*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_self_upper_update_reverses_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(4*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A == 1);
  known_result.add_constraint(-B >= 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
positive_self_upper_update_translates_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(4*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A == 1);
  known_result.add_constraint(B >= 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
double_self_upper_update_halves_post_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(7*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(7*A == 1);
  known_result.add_constraint(B >= 2);

  bool ok = check_result(bds, known_result, "2.13e-8", "1.25e-8", "8.52e-9");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_double_self_upper_update_derives_upper_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(5*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(5*A == 1);
  known_result.add_constraint(-B >= 2);

  bool ok = check_result(bds, known_result, "2.69e-8", "1.72e-8", "1.20e-8");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
fixed_positive_contributor_tightens_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(-2*B >= 3);

  bool ok = check_result(bds, known_result, "2.89e-7", "1.85e-7", "1.40e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 3*A-2*B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
fixed_negative_contributor_tightens_negative_self_preimage() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(B >= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(-2*B >= 5);

  bool ok = check_result(bds, known_result, "5.27e-7", "3.53e-7", "2.59e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
positive_free_contributor_derives_fractional_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B >= 7);
  bds.add_constraint(3*C <= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*B <= 14);
  known_result.add_constraint(3*B - 3*A <= 13);
  known_result.add_constraint(3*B - 3*C <= 7);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(bds, known_result, "5.48e-6", "2.97e-6", "1.77e-6");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_bounded_contributor_derives_fractional_upper_bounds() {
  // If the Coefficient type is not wide enough, do nothing.
  if (std::numeric_limits<Coefficient>::is_bounded
      && (std::numeric_limits<Coefficient>::min() > -203
          || std::numeric_limits<Coefficient>::max() < 629))
    return true;

  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B >= 7);
  bds.add_constraint(3*C <= 7);
  bds.add_constraint(5*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(20*B <= -203);
  known_result.add_constraint(60*A - 60*B >= 629);
  known_result.add_constraint(20*C - 20*B >= 231);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(bds, known_result, "4.48e-6", "2.36e-6", "1.36e-6");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_denominator_unbounded_contributor_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B >= 7);
  bds.add_constraint(3*C <= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(bds, known_result, "3.68e-7", "2.41e-7", "1.79e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_denominator_bounded_contributor_derives_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B >= 7);
  bds.add_constraint(3*C <= 7);
  bds.add_constraint(5*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(12*B >= -35);
  known_result.add_constraint(4*A - 4*B <= 13);
  known_result.add_constraint(4*C - 4*B <= 21);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(bds, known_result, "1.0e-5", "1.0e-5", "1.0e-5");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_denominator_lower_update_derives_upper_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B <= 7);
  bds.add_constraint(3*C <= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*B <= 35);
  known_result.add_constraint(3*B - 3*A <= 34);
  known_result.add_constraint(3*B - 3*C <= 28);
  known_result.add_constraint(3*C <= 7);

  bool ok = check_result(bds, known_result, "7.39e-6", "4.07e-6", "2.55e-6");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
negative_denominator_lower_update_uses_opposite_endpoint() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B <= 7);
  bds.add_constraint(3*C <= 7);
  bds.add_constraint(5*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(20*B <= 27);
  known_result.add_constraint(60*B - 60*A <= 61);
  known_result.add_constraint(20*C - 20*B >= 1);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(bds, known_result, "1.0e-5", "1.0e-5", "1.0e-5");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
unbounded_post_upper_direction_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(3*A == 1);
  bds.add_constraint(2*B >= 7);
  bds.add_constraint(3*C <= 7);
  bds.add_constraint(5*C >= 7);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A == 1);
  known_result.add_constraint(3*C <= 7);
  known_result.add_constraint(5*C >= 7);

  bool ok = check_result(bds, known_result, "4.26e-7", "2.44e-7", "1.79e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

// Keep old v free and use a separate coordinate for v' in the exact oracle.
// Existential projection uses no affine image or preimage implementation.
/*! @verifies PPL-SPEC-001114 */
bool
check_noninvertible_preimage(bool post_lower, Relation_Symbol rel,
                            const Linear_Expression& rhs,
                            const C_Polyhedron& expected,
                            int d, bool minimize_first, int divisor = 1) {
  const Variable v(0), z(1), after(3);
  TBD_Shape post(3);
  post.add_constraint(z == 1);
  post.add_constraint(post_lower ? v >= 4 : v <= 4);
  C_Polyhedron literal_post(3);
  literal_post.add_constraint(z == 1);
  literal_post.add_constraint(post_lower ? v >= 4 : v <= 4);
  TBD_Shape actual(post);
  if (minimize_first) {
    const Constraint_System minimized = actual.minimized_constraints();
    C_Polyhedron exported(3);
    exported.add_constraints(minimized);
    if (exported != literal_post)
      return false;
  }

  C_Polyhedron projected(4);
  projected.add_constraint(z == 1);
  projected.add_constraint(post_lower ? after >= 4 : after <= 4);
  projected.add_constraint(rel == LESS_OR_EQUAL ? divisor*after <= rhs
                                              : divisor*after >= rhs);
  projected.remove_higher_space_dimensions(3);

  const Linear_Expression expr = d*rhs;
  const Linear_Expression saved_expr(expr);
  const Coefficient denominator(d*divisor), saved_denominator(denominator);
  actual.generalized_affine_preimage(v, rel, expr, denominator);
  const C_Polyhedron result(actual);
  const C_Polyhedron unchanged_post(post);
  const bool ok = actual.space_dimension() == 3 && actual.OK()
    && projected.space_dimension() == 3 && projected.OK()
    && expected.space_dimension() == 3 && expected.OK()
    && result == projected && projected == expected
    && unchanged_post == literal_post && post.space_dimension() == 3 && post.OK()
    && expr.space_dimension() == rhs.space_dimension()
    && expr.coefficient(v) == 0 && expr.is_equal_to(saved_expr)
    && denominator == saved_denominator;
  nout << "noninvertible preimage: post_lower=" << post_lower
       << ", relation=" << rel << ", denominator=" << d*divisor
       << ", divisor=" << divisor
       << ", minimized=" << minimize_first << '\n';
  print_constraints(actual, "*** computed preimage ***");
  if (!ok) {
    print_constraints(projected, "*** projected preimage ***");
    print_constraints(expected, "*** hand-derived preimage ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
noninvertible_triangular_preimages() {
  const Variable z(1), w(2);
  const Linear_Expression triangular = w + 2*z + 1;
  if (triangular.space_dimension() != 3)
    return false;
  C_Polyhedron free_preimage(3);
  free_preimage.add_constraint(z == 1);
  C_Polyhedron lower_preimage(free_preimage);
  lower_preimage.add_constraint(w >= 1);
  C_Polyhedron upper_preimage(free_preimage);
  upper_preimage.add_constraint(w <= 1);
  bool ok = true;
  for (int d : {2, -2}) {
    for (bool minimized : {false, true}) {
      // A witness v' between 4 and w+3 imposes the indicated bound on w.
      ok &= check_noninvertible_preimage(true, LESS_OR_EQUAL, triangular,
                                         lower_preimage, d, minimized);
      ok &= check_noninvertible_preimage(false, GREATER_OR_EQUAL, triangular,
                                         upper_preimage, d, minimized);
      // The same-direction pairs admit a witness arbitrarily far away.
      ok &= check_noninvertible_preimage(false, LESS_OR_EQUAL, triangular,
                                         free_preimage, d, minimized);
      ok &= check_noninvertible_preimage(true, GREATER_OR_EQUAL, triangular,
                                         free_preimage, d, minimized);
      // Fixed z makes the tight bound 4 and slack bounds 5 and 3 redundant.
      // Exercise both deduction directions with coefficient ratios 2 and 1/2.
      for (int divisor : {1, 2}) {
        const Linear_Expression tight = divisor == 1 ? 2*z + 2 : z + 7;
        const Linear_Expression upper = divisor == 1 ? 2*z + 3 : z + 9;
        const Linear_Expression lower = divisor == 1 ? 2*z + 1 : z + 5;
        if (tight.space_dimension() != 2 || upper.space_dimension() != 2
            || lower.space_dimension() != 2)
          return false;
        ok &= check_noninvertible_preimage(false, LESS_OR_EQUAL, tight,
                                           free_preimage, d, minimized, divisor);
        ok &= check_noninvertible_preimage(true, GREATER_OR_EQUAL, tight,
                                           free_preimage, d, minimized, divisor);
        ok &= check_noninvertible_preimage(false, LESS_OR_EQUAL, upper,
                                           free_preimage, d, minimized, divisor);
        ok &= check_noninvertible_preimage(true, GREATER_OR_EQUAL, lower,
                                           free_preimage, d, minimized, divisor);
      }
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
noninvertible_signed_support_preimages() {
  const Variable v(0), z(1), w(2), after(3);
  const Linear_Expression rhs = w - 2*z + 4;
  Constraint_System box;
  box.insert(z >= 1);
  box.insert(z <= 2);
  box.insert(w >= 0);
  box.insert(w <= 1);
  bool ok = true;
  for (int d : {1, -1}) {
    for (unsigned int case_id = 0; case_id != 4; ++case_id) {
      const bool lower_post = case_id < 2;
      const Relation_Symbol rel = lower_post ? LESS_OR_EQUAL
                                            : GREATER_OR_EQUAL;
      const int bound = case_id == 0 || case_id == 2 ? 4
                      : case_id == 1 ? 3 : 0;
      TBD_Shape actual(3);
      actual.add_constraints(box);
      actual.add_constraint(lower_post ? v >= bound : v <= bound);

      // Project the independent post-state variable from the exact relation.
      C_Polyhedron projected(4);
      projected.add_constraints(box);
      projected.add_constraint(lower_post ? after >= bound : after <= bound);
      projected.add_constraint(lower_post ? after <= rhs : after >= rhs);
      projected.remove_higher_space_dimensions(3);

      // On the box, rhs ranges from 0 at (z,w)=(2,0) to 3 at (1,1).
      // The old value of v is free in all four preimages.
      C_Polyhedron expected(3, case_id == 0 ? EMPTY : UNIVERSE);
      if (case_id != 0) {
        expected.add_constraints(box);
        if (case_id == 1) {
          expected.add_constraint(z == 1);
          expected.add_constraint(w == 1);
        }
        else if (case_id == 3) {
          expected.add_constraint(z == 2);
          expected.add_constraint(w == 0);
        }
      }
      // For case 2, choosing the post-state value 4 witnesses the whole box.
      C_Polyhedron supported(expected);
      if (case_id == 1 || case_id == 3) {
        supported = C_Polyhedron(3);
        supported.add_constraints(box);
        supported.add_constraint(case_id == 1 ? w == 1 : w == 0);
      }
      // BD deduces the tight bound on w using the appropriate endpoint of z.
      // It may retain less than the exact corner, or improve on this bound.
      actual.generalized_affine_preimage(v, rel, d*rhs, Coefficient(d));
      const C_Polyhedron result(actual);
      const bool case_ok = actual.space_dimension() == 3 && actual.OK()
        && projected.space_dimension() == 3 && projected.OK()
        && expected.space_dimension() == 3 && expected.OK()
        && supported.space_dimension() == 3 && supported.OK()
        && result.contains(projected) && supported.contains(result)
        && projected == expected;
      nout << "signed-support preimage: case=" << case_id
           << ", denominator=" << d << '\n';
      print_constraints(actual, "*** computed preimage ***");
      if (!case_ok) {
        print_constraints(projected, "*** projected preimage ***");
        print_constraints(expected, "*** hand-derived preimage ***");
        print_constraints(supported, "*** required precision ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
noninvertible_free_contributor_preimages() {
  const Variable A(0), B(1), C(2), after(3);
  const std::array<int, 3> slopes = {{ 1, 2, -1 }};
  bool ok = true;
  for (unsigned int test = 0; test != 4; ++test) {
    const bool two_free = test == 3;
    const Linear_Expression rhs = two_free ? B + C + 1
      : slopes[test]*B + C + 1;
    // Multiplying numerator and denominator by the same nonzero value
    // leaves the affine relation unchanged, including its direction.
    const Coefficient denominator(test%2 == 0 ? 2 : -1);
    const Linear_Expression expression = denominator*rhs;
    const Linear_Expression saved_expression(expression);
    const Coefficient saved_denominator(denominator);
    for (unsigned int lower_post = 0; lower_post != 2; ++lower_post) {
      const Relation_Symbol relation = lower_post != 0
        ? LESS_OR_EQUAL : GREATER_OR_EQUAL;
      TBD_Shape input(3);
      input.add_constraint(lower_post != 0 ? A >= 0 : A <= 0);
      if (!two_free) {
        input.add_constraint(C >= 0);
        input.add_constraint(C <= 2);
      }
      const TBD_Shape snapshot(input);
      TBD_Shape result(input);

      // Existence of a post-state A>=0 with A<=rhs means rhs>=0;
      // existence of A<=0 with A>=rhs means rhs<=0. The old A is free.
      C_Polyhedron expected(3);
      if (!two_free) {
        expected.add_constraint(C >= 0);
        expected.add_constraint(C <= 2);
      }
      expected.add_constraint(lower_post != 0 ? rhs >= 0 : rhs <= 0);
      C_Polyhedron projected(4);
      if (!two_free) {
        projected.add_constraint(C >= 0);
        projected.add_constraint(C <= 2);
      }
      projected.add_constraint(lower_post != 0 ? after >= 0 : after <= 0);
      projected.add_constraint(lower_post != 0 ? after <= rhs : after >= rhs);
      projected.remove_higher_space_dimensions(3);

      C_Polyhedron supported(3);
      if (!two_free) {
        supported.add_constraint(C >= 0);
        supported.add_constraint(C <= 2);
        if (test == 0) {
          // B+C+1>=0 with C<=2 implies B>=-3; the reverse
          // relation with C>=0 implies B<=-1. These bounds are native.
          supported.add_constraint(lower_post != 0 ? B >= -3 : B <= -1);
        }
      }
      // Other free slopes need not admit a native difference bound.
      // Check sound enclosure rather than require an optimal abstraction.
      result.generalized_affine_preimage(A, relation, expression, denominator);
      const C_Polyhedron geometry(result);
      const bool oracle = projected == expected && expected.OK();
      const bool enclosure = geometry.contains(expected)
        && supported.contains(geometry);
      const bool preserved = input == snapshot && input.OK()
        && expression.is_equal_to(saved_expression) && denominator == saved_denominator;
      const bool invariants = result.space_dimension() == 3 && result.OK();
      nout << "free-contributor preimage: case=" << test
           << " lower-post=" << lower_post << " oracle=" << oracle
           << " enclosure=" << enclosure << " preserved=" << preserved
           << " invariants=" << invariants << '\n';
      if (!enclosure) {
        print_constraints(result, "*** actual free-contributor preimage ***");
        print_constraints(expected, "*** exact eliminated halfspace ***");
        print_constraints(supported, "*** required native bounds ***");
      }
      ok = oracle && enclosure && preserved && invariants && ok;
    }
  }
  return ok;
}


// Rename the post-state target to an independent highest dimension, add
// the transition relation, then eliminate that dimension.  This exact
// oracle uses no affine image or preimage operation.
/*!
  @verifies PPL-SPEC-001114
*/
C_Polyhedron
project_destructive_preimage(const Constraint_System& post, Variable target,
                             Relation_Symbol relation,
                             const Linear_Expression& expression,
                             const Coefficient& denominator) {
  const Variable after(4);
  C_Polyhedron exact(5);
  for (const Constraint& c : post) {
    Linear_Expression renamed(c.expression());
    const Coefficient coefficient = c.coefficient(target);
    renamed -= coefficient*target;
    renamed += coefficient*after;
    exact.add_constraint(c.is_equality() ? renamed == 0 : renamed >= 0);
  }
  const Linear_Expression lhs = denominator*after;
  if (relation == EQUAL)
    exact.add_constraint(lhs == expression);
  else {
    const bool use_less = (relation == LESS_OR_EQUAL) == (denominator > 0);
    exact.add_constraint(use_less ? lhs <= expression : lhs >= expression);
  }
  exact.remove_higher_space_dimensions(4);
  return exact;
}

// Non-native halfspaces may admit a non-optimal approximation.  Require
// exact soundness and two independently justified native envelopes rather
// than equating the result with the current implementation's precision.
/*! @verifies PPL-SPEC-001114 */
bool
check_destructive_preimage(const Constraint_System& post, Variable target,
                          Relation_Symbol relation,
                          const Linear_Expression& rhs, int divisor,
                          const C_Polyhedron& literal,
                          const Constraint_System& ideal,
                          const Constraint_System& coarse,
                          TBD_Shape* completed = nullptr) {
  TBD_Shape input(4);
  input.add_constraints(post);
  const TBD_Shape snapshot(input);
  TBD_Shape actual(input);
  const Linear_Expression saved_rhs(rhs);
  const Coefficient denominator(divisor), saved_denominator(denominator);
  const C_Polyhedron projected
    = project_destructive_preimage(post, target, relation, rhs, denominator);
  TBD_Shape ideal_shape(4), coarse_shape(4);
  ideal_shape.add_constraints(ideal);
  coarse_shape.add_constraints(coarse);
  actual.generalized_affine_preimage(target, relation, rhs, denominator);
  const C_Polyhedron geometry(actual);
  const bool oracle = projected == literal && literal.OK();
  const bool enclosure = geometry.contains(projected)
    && actual.contains(ideal_shape) && coarse_shape.contains(actual);
  const bool preserved = input == snapshot && input.OK()
    && rhs.is_equal_to(saved_rhs) && denominator == saved_denominator;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();
  nout << "destructive preimage: target=" << target.id()
       << " relation=" << relation << " denominator=" << denominator
       << " oracle=" << oracle << " enclosure=" << enclosure
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  if (!oracle || !enclosure) {
    print_constraints(actual, "*** computed destructive preimage ***");
    print_constraints(projected, "*** independently projected preimage ***");
    print_constraints(literal, "*** literal exact preimage ***");
    print_constraints(coarse_shape, "*** required coarse envelope ***");
  }
  if (completed != nullptr)
    *completed = actual;
  return oracle && enclosure && preserved && invariants;
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
fixed_post_general_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B >= -2);
  frame.insert(B <= 3);
  frame.insert(D == 5);
  Constraint_System post(frame);
  post.insert(A == 3);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? C + 2*B >= 2 : C + 2*B <= 2);
    Constraint_System coarse(frame);
    coarse.insert(less ? C >= -4 : C <= 6);
    Constraint_System ideal(coarse);

    // The old A is free: only its independent post-state value is fixed.
    for (int d : {1, -1})
      ok = check_destructive_preimage(post, A, relation,
                                     d*(C + 2*B + 1), d,
                                     literal, ideal, coarse) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
reflected_donor_preimages() {
  const Variable B(1);
  bool ok = true;
  for (bool target_first : {true, false}) {
    const Variable target(target_first ? 0 : 3);
    const Variable donor(target_first ? 2 : 0);
    const Variable frame_var(target_first ? 3 : 2);
    Constraint_System frame;
    frame.insert(B >= -2);
    frame.insert(B <= 3);
    frame.insert(frame_var == 5);
    Constraint_System post(frame);
    post.insert(target == 3);
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      const bool less = relation == LESS_OR_EQUAL;
      C_Polyhedron literal(4);
      literal.add_constraints(frame);
      literal.add_constraint(less ? donor <= 2*B - 2 : donor >= 2*B - 2);
      Constraint_System ideal(frame);
      ideal.insert(less ? donor <= 4 : donor >= -6);
      ideal.insert(less ? donor - B <= 1 : donor - B >= -4);

      Constraint_System coarse(frame);

      for (int d : {1, -1})
        ok = check_destructive_preimage(post, target, relation,
                                       d*(-donor + 2*B + 1), d,
                                       literal, ideal, coarse) && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
correlated_post_nonunit_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B >= 0);
  frame.insert(B <= 2);
  Constraint_System post(frame);
  post.insert(A - B == 2);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? 2*C - 3*D >= 1 : 2*C - 3*D <= 1);
    // Both donors are free.  The nonunit halfspace bounds no unary or
    // native unit-coefficient pair, so its native hull is just the frame.
    for (int d : {1, -1})
      ok = check_destructive_preimage(post, A, relation,
                                     d*(2*C - 3*D + B + 1), d,
                                     literal, frame, frame) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001114 */
bool
fractional_preimage_overwrite_history() {
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System frame;
  frame.insert(B == 1);
  frame.insert(D == 5);
  Constraint_System post(frame);
  post.insert(A >= 1);
  post.insert(A <= 3);
  bool ok = true;
  for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
    const bool less = relation == LESS_OR_EQUAL;
    C_Polyhedron literal(4);
    literal.add_constraints(frame);
    literal.add_constraint(less ? 2*C >= 3 : 2*C <= 7);
    Constraint_System ideal(frame), coarse(frame);
    ideal.insert(less ? 2*C >= 3 : 2*C <= 7);
    coarse.insert(less ? C >= 1 : C <= 4);
    for (int d : {2, -2}) {
      TBD_Shape first(4);
      const bool first_ok = check_destructive_preimage
        (post, A, relation, (d/2)*(2*C + B - 2), d,
         literal, ideal, coarse, &first);
      // A second destructive preimage moves the retained C bound onto A.
      // Its equality dispatch is affine_preimage, not private refine(EQUAL).
      const TBD_Shape snapshot(first);
      const Constraint_System first_constraints = first.constraints();
      const C_Polyhedron projected = project_destructive_preimage
        (first_constraints, C, EQUAL, A + 1, Coefficient(1));
      first.generalized_affine_preimage(C, EQUAL, A + 1);
      TBD_Shape final_ideal(4), final_coarse(4);
      final_ideal.add_constraints(frame);
      final_coarse.add_constraints(frame);
      final_ideal.add_constraint(less ? 2*A >= 1 : 2*A <= 5);
      final_coarse.add_constraint(less ? A >= 0 : A <= 3);
      const bool history_ok = first.space_dimension() == 4 && first.OK()
        && C_Polyhedron(first).contains(projected)
        && first.contains(final_ideal) && final_coarse.contains(first)
        && snapshot.OK();
      nout << "fractional overwrite history: relation=" << relation
           << " denominator=" << d << " valid=" << history_ok << '\n';
      if (!history_ok)
        print_constraints(first, "*** computed two-step preimage ***");
      ok = first_ok && history_ok && ok;
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
opposing_post_and_donor_ray_preimages() {
  const Variable A(0), B(1), C(2), D(3);
  bool ok = true;
  for (bool lower_donor : {true, false}) {
    Constraint_System frame;
    frame.insert(B >= 0);
    frame.insert(B <= 2);
    frame.insert(D == 5);
    frame.insert(lower_donor ? C >= 0 : C <= 0);
    Constraint_System post(frame);
    post.insert(lower_donor ? A <= -3 : A >= 9);
    for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
      // C+2B+1 is >=1 for the lower ray and <=5 for the upper ray.
      // Opposing post bounds either contradict that range or admit all
      // donors by choosing the independent post target far enough away.
      const bool empty = lower_donor ? relation == GREATER_OR_EQUAL
                                    : relation == LESS_OR_EQUAL;
      C_Polyhedron literal(4, empty ? EMPTY : UNIVERSE);
      Constraint_System envelope;
      if (empty)
        envelope.insert(Linear_Expression(0) == 1);
      else {
        literal.add_constraints(frame);
        envelope = frame;
      }
      for (int d : {1, -1})
        ok = check_destructive_preimage(post, A, relation,
                                       d*(C + 2*B + 1), d,
                                       literal, envelope, envelope) && ok;
    }
  }
  return ok;
}


// Check documented rejection contracts before the empty-set shortcuts.
// The literal oracle is constructed independently and never queries the
// receiver before the rejected operation, retaining pending empty histories.
/*! @verifies PPL-SPEC-001114 */
template <typename Operation>
bool
preimage_contract_rejection_preserves_receiver(Operation operation,
                                               dimension_type min_dim = 0) {
  for (dimension_type dim : {0U, 1U, 3U}) {
    if (dim < min_dim)
      continue;
    for (unsigned state = 0; state != 4; ++state) {
      if (dim == 0 && state > 1)
        continue;
      const Degenerate_Element kind = state == 0 ? EMPTY : UNIVERSE;
      TBD_Shape receiver(dim, kind);
      C_Polyhedron literal(dim, kind);
      Constraint_System cs;
      if (state == 2) {
        const Variable A(0);
        cs.insert(A >= 0);
        cs.insert(A <= 2);
        if (dim == 3) {
          const Variable B(1), C(2);
          cs.insert(B-A == 1);
          cs.insert(C <= 3);
        }
      }
      else if (state == 3) {
        const Variable A(0);
        if (dim == 1) {
          cs.insert(A >= 0);
          cs.insert(A <= -1);
        }
        else {
          const Variable B(1), C(2);
          // Summing these three rows gives 0 <= -1.
          cs.insert(A-B <= 0);
          cs.insert(B-C <= 0);
          cs.insert(C-A <= -1);
        }
      }
      receiver.add_constraints(cs);
      literal.add_constraints(cs);
      bool caught = false;
      try {
        operation(receiver, dim);
      }
      catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
      if (dim != 0) {
        // A'=A has the identity preimage: a valid operation after rejection
        // must preserve the same literal set, including an empty receiver.
        receiver.generalized_affine_preimage(Variable(0), EQUAL, Variable(0));
      }
      else {
        receiver.intersection_assign(TBD_Shape(0, UNIVERSE));
      }
      if (receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001114
*/
bool
generalized_preimage_zero_denominator_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TBD_Shape& receiver, dimension_type) {
      receiver.generalized_affine_preimage
        (Variable(0), LESS_OR_EQUAL, Linear_Expression(1), Coefficient(0));
    });
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
generalized_preimage_invalid_target_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TBD_Shape& receiver, dimension_type dim) {
      receiver.generalized_affine_preimage
        (Variable(dim), LESS_OR_EQUAL, Linear_Expression(1));
    });
}

/*! @verifies PPL-SPEC-001114 */
bool
generalized_preimage_oversized_expression_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TBD_Shape& receiver, dimension_type dim) {
      Linear_Expression expr;
      expr.set_space_dimension(dim+1);
      receiver.generalized_affine_preimage(Variable(0), LESS_OR_EQUAL, expr);
    }, 1);
}

/*!
  @verifies PPL-SPEC-001114
*/
bool
generalized_preimage_unsupported_relations_preserve_receiver() {
  for (Relation_Symbol relation : {LESS_THAN, GREATER_THAN, NOT_EQUAL}) {
    if (!preimage_contract_rejection_preserves_receiver(
          [relation](TBD_Shape& receiver, dimension_type) {
            receiver.generalized_affine_preimage
              (Variable(0), relation, Linear_Expression(1));
          }, 1))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(compatible_constant_lower_update_forgets_target);
  DO_TEST(incompatible_constant_upper_update_has_empty_preimage);
  DO_TEST(negative_self_upper_update_reverses_post_lower_bound);
  DO_TEST(positive_self_upper_update_translates_post_lower_bound);
  DO_TEST(double_self_upper_update_halves_post_lower_bound);
  DO_TEST(negative_double_self_upper_update_derives_upper_bound);
  DO_TEST(fixed_positive_contributor_tightens_negative_self_preimage);
  DO_TEST(fixed_negative_contributor_tightens_negative_self_preimage);
  DO_TEST(positive_free_contributor_derives_fractional_difference_bounds);
  DO_TEST(negative_bounded_contributor_derives_fractional_upper_bounds);
  DO_TEST(negative_denominator_unbounded_contributor_forgets_target);
  DO_TEST(negative_denominator_bounded_contributor_derives_lower_bound);
  DO_TEST(negative_denominator_lower_update_derives_upper_difference_bounds);
  DO_TEST(negative_denominator_lower_update_uses_opposite_endpoint);
  DO_TEST(unbounded_post_upper_direction_forgets_target);
  DO_TEST(noninvertible_triangular_preimages);
  DO_TEST(noninvertible_signed_support_preimages);
  DO_TEST(noninvertible_free_contributor_preimages);
  DO_TEST(fixed_post_general_preimages);
  DO_TEST(reflected_donor_preimages);
  DO_TEST(correlated_post_nonunit_preimages);
  DO_TEST(fractional_preimage_overwrite_history);
  DO_TEST(opposing_post_and_donor_ray_preimages);
  DO_TEST(generalized_preimage_zero_denominator_preserves_receiver);
  DO_TEST(generalized_preimage_invalid_target_preserves_receiver);
  DO_TEST(generalized_preimage_oversized_expression_preserves_receiver);
  DO_TEST(generalized_preimage_unsupported_relations_preserve_receiver);
END_MAIN
