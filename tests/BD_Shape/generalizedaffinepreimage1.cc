/* Test BD_Shape::generalized_affine_preimage().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <limits>

namespace {

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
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

bool
test07() {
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

bool
test08() {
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

bool
test09() {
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

bool
test10() {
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

bool
test11() {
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

bool
test12() {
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

bool
test13() {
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

bool
test14() {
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

bool
test15() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(noninvertible_triangular_preimages);
  DO_TEST(noninvertible_signed_support_preimages);
  DO_TEST(noninvertible_free_contributor_preimages);
END_MAIN
