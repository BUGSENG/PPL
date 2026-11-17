/* Test Polyhedron::bounded_affine_preimage().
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
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimage_matches_explicit_existential_projection() {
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

  // A longer way of computing the bounded affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  known_result.add_constraint(7-A <= B);
  known_result.add_constraint(B <= A+3);
  Variables_Set var_set;
  var_set.insert(B);
  known_result.remove_space_dimensions(var_set);

  ph.bounded_affine_preimage(B, 7-A, A+3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph.bounded_affine_preimage(B, 7-A, A+3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
self_referential_bounded_preimage_matches_projection() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 3);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 3);
  ph.add_constraint(A - B <= 1);
  ph.add_constraint(A - B >= -1);

  print_constraints(ph, "*** ph ***");

  // A longer way of computing the bounded affine preimage below.
  C_Polyhedron known_result(ph);
  known_result.add_space_dimensions_and_embed(1);
  Variable C(2);
  known_result.add_constraint(7 - 3*A + 2*C <= B);
  known_result.add_constraint(B <= C + 5*A - 3);
  Variables_Set var_set;
  var_set.insert(B);
  known_result.remove_space_dimensions(var_set);

  ph.bounded_affine_preimage(B, 7-3*A+2*B, B+5*A-3);

  bool ok = (ph == known_result);

  print_generators(ph, "*** "
                   "ph.bounded_affine_preimage(B, 7-3*A+2*B, B+5*A-3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
reversed_preimage_interval_is_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(A == B);

  print_constraints(ph, "*** ph ***");

  ph.bounded_affine_preimage(A, B+5, A-3);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph.bounded_affine_preimage(A, B+5, A-3) ***");

  return ok;
}


// The postcondition is 0<=B<=2, B<=A'<=B+2.  Intersecting that
// interval with [(A+1)/2,(A+5)/2] gives -5<=A-2B<=3.
/*!
 * @verifies PPL-SPEC-001353
 */
bool
rational_preimage_bounds_preserve_exact_strip() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*A + 2*B));
  gs.insert(point(4*A + 2*B));
  const C_Polyhedron post(gs);
  C_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  expected.add_constraint(A - 2*B >= -5);
  expected.add_constraint(A - 2*B <= 3);
  bool ok = true;
  for (int denominator : {2, -2}) {
    C_Polyhedron actual(post);
    const Linear_Expression lower
      = denominator > 0 ? A + 1 : -A - 1;
    const Linear_Expression upper
      = denominator > 0 ? A + 5 : -A - 5;
    actual.bounded_affine_preimage(A, lower, upper, denominator);
    const bool case_ok = actual == expected && actual.OK();
    nout << "mixed bounded preimage, denominator " << denominator
         << ": " << case_ok << "\n";
    if (!case_ok) {
      print_constraints(actual, "*** actual mixed bounded preimage ***");
      print_constraints(expected, "*** expected mixed bounded preimage ***");
    }
    ok &= case_ok;
  }
  return ok;
}

// Bounds independent of the overwritten coordinate can overlap the
// post interval everywhere, or miss it everywhere.  The former leaves
// the old coordinate unrestricted; the latter has no preimage.
/*!
 * @verifies PPL-SPEC-001353
 */
bool
independent_preimage_bounds_free_or_empty_overwritten_coordinate() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*A + 2*B));
  gs.insert(point(4*A + 2*B));
  const C_Polyhedron post(gs);
  bool ok = true;
  for (bool disjoint : {false, true}) {
    for (int denominator : {1, -2}) {
      const int lower_offset = disjoint ? 3 : -1;
      const int upper_offset = disjoint ? 4 : 1;
      const Linear_Expression lower
        = denominator*(B + lower_offset);
      const Linear_Expression upper
        = denominator*(B + upper_offset);
      C_Polyhedron actual(post);
      actual.bounded_affine_preimage(A, lower, upper, denominator);
      C_Polyhedron expected(2, disjoint ? EMPTY : UNIVERSE);
      if (!disjoint) {
        expected.add_constraint(B >= 0);
        expected.add_constraint(B <= 2);
      }
      const bool case_ok = actual == expected && actual.OK();
      nout << "independent bounds, disjoint " << disjoint
           << ", denominator " << denominator << ": " << case_ok << "\n";
      if (!case_ok) {
        print_constraints(actual, "*** actual independent bounded preimage ***");
        print_constraints(expected, "*** expected independent bounded preimage ***");
      }
      ok &= case_ok;
    }
  }
  return ok;
}

// Open post endpoints remain open after existential projection:
// (B,B+2) intersects [A,A+1] iff -1<A-B<2.
/*!
 * @verifies PPL-SPEC-001353
 */
bool
strict_post_endpoints_remain_open_after_preimage() {
  const Variable A(0), B(1);
  Generator_System gs;
  gs.insert(closure_point());
  gs.insert(closure_point(2*A));
  gs.insert(closure_point(2*A + 2*B));
  gs.insert(closure_point(4*A + 2*B));
  gs.insert(point(A));
  gs.insert(point(3*A + 2*B));
  const NNC_Polyhedron post(gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 2);
  expected.add_constraint(A - B > -1);
  expected.add_constraint(A - B < 2);
  bool ok = true;
  for (int denominator : {1, -1}) {
    NNC_Polyhedron actual(post);
    actual.bounded_affine_preimage(A, denominator*A,
                                  denominator*(A + 1), denominator);
    const bool case_ok = actual == expected && actual.OK();
    nout << "open bounded preimage, denominator " << denominator
         << ": " << case_ok << "\n";
    if (!case_ok) {
      print_constraints(actual, "*** actual open bounded preimage ***");
      print_constraints(expected, "*** expected open bounded preimage ***");
    }
    ok &= case_ok;
  }
  return ok;
}


/*!
  @verifies PPL-SPEC-001353
*/
template <typename Operation>
bool
bounded_rejection_preserves_input(const C_Polyhedron& original,
                                 Operation operation) {
  C_Polyhedron actual(original);
  bool caught = false;
  try { operation(actual); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && actual.OK() && actual == original;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimage_rejects_parameters_before_empty_shortcuts() {
  for (dimension_type dim : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const C_Polyhedron original(dim, kind);
      Linear_Expression oversized(1);
      oversized.set_space_dimension(dim+1);
      if (!bounded_rejection_preserves_input(original, [](C_Polyhedron& x) {
            x.bounded_affine_preimage(Variable(0), Linear_Expression(0), Linear_Expression(1), 0);
          })
          || !bounded_rejection_preserves_input(original, [dim](C_Polyhedron& x) {
            x.bounded_affine_preimage(Variable(dim), Linear_Expression(0), Linear_Expression(1));
          }))
        return false;
      if (dim != 0
          && (!bounded_rejection_preserves_input(original,
                 [&oversized](C_Polyhedron& x) {
                   x.bounded_affine_preimage(Variable(0), oversized, Linear_Expression(1));
                 })
              || !bounded_rejection_preserves_input(original,
                 [&oversized](C_Polyhedron& x) {
                   x.bounded_affine_preimage(Variable(0), Linear_Expression(0), oversized);
                 })))
        return false;
      C_Polyhedron valid(original);
      valid.add_space_dimensions_and_embed(1);
      valid.bounded_affine_preimage(Variable(0), Variable(0),
                                    Variable(0)+1);
      if (!valid.OK() || valid != C_Polyhedron(dim+1, kind))
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimage_eliminates_a_free_old_coordinate_with_both_signs() {
  const Variable A(0), B(1);
  for (int d : {-2, -1, 1, 2}) {
    C_Polyhedron actual(2);
    actual.add_constraint(A >= 2); actual.add_constraint(A <= 4);
    actual.add_constraint(B >= -1); actual.add_constraint(B <= 1);
    actual.bounded_affine_preimage(A, d*(2*B-1), d*(2*B+1), d);
    // [2B-1,2B+1] meets [2,4] iff 1/2 <= B <= 5/2.
    C_Polyhedron literal(2);
    literal.add_constraint(2*B >= 1); literal.add_constraint(B <= 1);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimage_retains_self_dependent_strip_boundaries() {
  const Variable A(0), B(1);
  for (int d : {-2, -1, 1, 2}) {
    C_Polyhedron actual(2);
    actual.add_constraint(A >= 2); actual.add_constraint(A <= 4);
    actual.add_constraint(B >= -1); actual.add_constraint(B <= 1);
    actual.bounded_affine_preimage(A, d*(A+B), d*(A+B+1), d);
    // [A+B,A+B+1] meets [2,4] iff 1 <= A+B <= 4.
    C_Polyhedron literal(2);
    literal.add_constraint(B >= -1); literal.add_constraint(B <= 1);
    literal.add_constraint(A+B >= 1); literal.add_constraint(A+B <= 4);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001353
 */
bool
bounded_preimage_handles_impossible_and_constant_update_intervals() {
  const Variable A(0), B(1);
  for (int d : {-2, -1, 1, 2}) {
    C_Polyhedron post(2);
    post.add_constraint(A >= 2); post.add_constraint(A <= 4);
    post.add_constraint(B >= -1); post.add_constraint(B <= 1);
    C_Polyhedron actual(post);
    actual.bounded_affine_preimage(A, Linear_Expression(d),
                                    Linear_Expression(5*d), d);
    C_Polyhedron literal(2);
    literal.add_constraint(B >= -1); literal.add_constraint(B <= 1);
    if (!actual.OK() || actual != literal)
      return false;
    actual = post;
    actual.bounded_affine_preimage(A, Linear_Expression(5*d),
                                    Linear_Expression(d), d);
    if (!actual.OK() || actual != C_Polyhedron(2, EMPTY))
      return false;
    actual = post;
    if (!actual.OK() || actual != post)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(bounded_preimage_matches_explicit_existential_projection);
  DO_TEST(self_referential_bounded_preimage_matches_projection);
  DO_TEST(reversed_preimage_interval_is_empty);
  DO_TEST(rational_preimage_bounds_preserve_exact_strip);
  DO_TEST(independent_preimage_bounds_free_or_empty_overwritten_coordinate);
  DO_TEST(strict_post_endpoints_remain_open_after_preimage);
  DO_TEST(bounded_preimage_rejects_parameters_before_empty_shortcuts);
  DO_TEST(bounded_preimage_eliminates_a_free_old_coordinate_with_both_signs);
  DO_TEST(bounded_preimage_retains_self_dependent_strip_boundaries);
  DO_TEST(bounded_preimage_handles_impossible_and_constant_update_intervals);
END_MAIN
